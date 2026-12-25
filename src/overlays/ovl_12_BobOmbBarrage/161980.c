/*
 * Bob-omb Barrage: the players and the bombs.
 * The lone player runs from side to side; the three players of the team pick up bombs, aim and throw them. States:
 * BARRAGE_PLAYER_ for the players, BARRAGE_BOMB_ for a bomb, which rolls up, is held, flies and explodes. Each player
 * has functions for the demo, the controller and the computer player.
 */
#include "common.h"
#include "types.h"
#include "overlays/ovl_12.h"
#include "game/board.h"
#include "game/pause.h"
#include "libfuncs.h"

/* a throw at the start of the game: direction, power and frames */
typedef struct BarrageThrow {
    /* 0x00 */ Vec dir;
    /* 0x0C */ f32 power;
    /* 0x10 */ s32 length;
} BarrageThrow;

typedef struct BarrageTurn {
    /* 0x00 */ f32 from;
    /* 0x04 */ f32 to;
    /* 0x08 */ f32 length;
    /* 0x0C */ s32 unk0C;
} BarrageTurn;

typedef struct BarrageStart {
    /* 0x00 */ Vec pos;
    /* 0x0C */ s32 unk0C;
} BarrageStart;

/* whether a player of the team has picked up the first bomb */
typedef struct BarrageReady {
    /* 0x00 */ s32 isReady;
    /* 0x04 */ s32 unk04; // only written
} BarrageReady;

extern s32 *bobOmbBarrage_PlayerFiles[];
extern s32 bobOmbBarrage_StageFiles[];
extern BarrageStart bobOmbBarrage_StartPlaces[4];
extern s32 bobOmbBarrage_LoneComPowerMin[4];
extern s32 bobOmbBarrage_LoneComPowerRange[4];
extern s32 bobOmbBarrage_LoneComStickRange[4];
extern s32 bobOmbBarrage_LoneComStickMin[4];
extern BarrageThrow bobOmbBarrage_DemoThrows[4];
extern BarrageTurn bobOmbBarrage_DemoTurns[4];
extern f32 bobOmbBarrage_DemoPower[4];
extern s32 bobOmbBarrage_DemoStick[4];
extern s32 bobOmbBarrage_TeamComStickRange[4];
extern s32 bobOmbBarrage_TeamComStickMin[4];
extern s32 bobOmbBarrage_TeamComSwing1[4];
extern s32 bobOmbBarrage_TeamComSwing2[4];
extern BarrageReady bobOmbBarrage_Ready[4];

void bobOmbBarrage_EmptyInit(omObjData *);
void bobOmbBarrage_EmptyMain(omObjData *object);
void bobOmbBarrage_BombsHide(void);
void bobOmbBarrage_ModelsInit(omObjData *obj);
void bobOmbBarrage_ModelsMain(omObjData *obj);
void bobOmbBarrage_PlayersInit(omObjData *obj);
void bobOmbBarrage_PlayersMain(omObjData *obj);
void bobOmbBarrage_PlayerUpdate(s32 index);
void bobOmbBarrage_LoneDemo(void);
void bobOmbBarrage_LonePad(void);
void bobOmbBarrage_LoneCom(void);
void bobOmbBarrage_TeamDemo(void);
void bobOmbBarrage_TeamPad(void);
void bobOmbBarrage_TeamCom(void);
void bobOmbBarrage_BombMain(s32 index);
s32 bobOmbBarrage_BombHitCheck(BarrageBomb *bomb);
s32 bobOmbBarrage_BombBounce(BarrageBomb *bomb);
s32 bobOmbBarrage_MotionDoneCheck(s16 model, s16 motion);
f32 bobOmbBarrage_Random(void);
void bobOmbBarrage_HeldBombsHide(void);
void bobOmbBarrage_MotionClear(void);
void bobOmbBarrage_TurnStart(f32 from, f32 to, s32 length);
void bobOmbBarrage_TurnUpdate(void);
void bobOmbBarrage_JumpStart(f32 height, s32 length);
void bobOmbBarrage_JumpUpdate(void);
void bobOmbBarrage_PlayerOrderSet(void);

// Clears who has picked up the first bomb.
void bobOmbBarrage_ReadyClear(void) {
    s32 i;

    bobOmbBarrage_ReadyTimer = 0;
    for (i = 0; i < 4; i++) {
        bobOmbBarrage_Ready[i].unk04 = 0;
        bobOmbBarrage_Ready[i].isReady = 0;
    }
}

// Chooses the player order and adds the object with the models.
omObjData *bobOmbBarrage_ModelsCreate(void) {
    omObjData *obj = omAddObj(6, 32, 0, -1, bobOmbBarrage_ModelsInit);

    bobOmbBarrage_PlayerOrderSet();
    bobOmbBarrage_ModelsInit(obj);
    return obj;
}

// Loads the field and the players with their motions.
void bobOmbBarrage_ModelsInit(omObjData *obj) {
    s32 character;
    s16 model;
    s32 i;

    obj->model[0] = ModelRead3(bobOmbBarrage_StageFiles[0], 0x289);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(obj->model[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[0], 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelCameraSet(obj->model[0], 15);

    obj->model[1] = ModelRead3(bobOmbBarrage_StageFiles[1], 0x289);
    Hu3DModelPosSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelCameraSet(obj->model[1], 15);

    obj->model[2] = ModelRead3(bobOmbBarrage_StageFiles[2], 0x299);
    Hu3DModelPosSet(obj->model[2], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(obj->model[2], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[2], 1.0f, 1.0f, 1.0f);
    Hu3DModelTaskModeSet(obj->model[2], 0x400);
    Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelCameraSet(obj->model[2], 15);
    Hu3DModelVtxBufferCopy(obj->model[2]);
    bobOmbBarrage_WaterScrollX = bobOmbBarrage_WaterScrollY = 0.0f;

    obj->model[3] = ModelRead3(bobOmbBarrage_StageFiles[3], 0x289);
    Hu3DModelPosSet(obj->model[3], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(obj->model[3], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[3], 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, 0);
    Hu3DModelCameraSet(obj->model[3], 15);
    HmfModelObjAttrSet(obj->model[3], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[3]);
    Hu3DModelVtxBufferCopy(obj->model[3]);

    for (i = 0; i < 4; i++) {
        character = gPlayers[bobOmbBarrage_PlayerNoGet(i)].character;
        model = i + 4;
        bobOmbBarrage_CurPlayer = &bobOmbBarrage_Players[i];
        if (i == 0) {
            obj->model[model] = ModelRead3(bobOmbBarrage_PlayerFiles[character][0], 0x299);
        } else {
            obj->model[model] = ModelRead3(bobOmbBarrage_PlayerFiles[character][1], 0x299);
        }
        Hu3DModelPosSet(obj->model[model], 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(obj->model[model], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[model], 1.0f, 1.0f, 1.0f);
        Hu3DModelAttrChange(obj->model[model], HU3D_ATTR_DISPOFF, 0);
        Hu3DModelTaskModeSet(obj->model[model], 0x800);
        if (i == 0) {
            bobOmbBarrage_CurPlayer->motions[0] = ModelRead3(bobOmbBarrage_PlayerFiles[character][2], 0x299);
            bobOmbBarrage_CurPlayer->motions[1] = ModelRead3(bobOmbBarrage_PlayerFiles[character][3], 0x299);
            bobOmbBarrage_CurPlayer->motions[5] = ModelRead3(bobOmbBarrage_PlayerFiles[character][7], 0x299);
            bobOmbBarrage_CurPlayer->motions[6] = ModelRead3(bobOmbBarrage_PlayerFiles[character][8], 0x299);
            bobOmbBarrage_CurPlayer->motions[7] = ModelRead3(bobOmbBarrage_PlayerFiles[character][9], 0x299);
        } else {
            bobOmbBarrage_CurPlayer->motions[0] = ModelRead3(bobOmbBarrage_PlayerFiles[character][2], 0x299);
            bobOmbBarrage_CurPlayer->motions[1] = ModelRead3(bobOmbBarrage_PlayerFiles[character][3], 0x299);
            bobOmbBarrage_CurPlayer->motions[9] = ModelRead3(bobOmbBarrage_PlayerFiles[character][11], 0x299);
            bobOmbBarrage_CurPlayer->motions[10] = ModelRead3(bobOmbBarrage_PlayerFiles[character][12], 0x299);
            bobOmbBarrage_CurPlayer->motions[11] = ModelRead3(bobOmbBarrage_PlayerFiles[character][13], 0x299);
            bobOmbBarrage_CurPlayer->motions[4] = ModelRead3(bobOmbBarrage_PlayerFiles[character][6], 0x299);
            bobOmbBarrage_CurPlayer->motions[7] = ModelRead3(bobOmbBarrage_PlayerFiles[character][9], 0x299);
            bobOmbBarrage_CurPlayer->motions[8] = ModelRead3(bobOmbBarrage_PlayerFiles[character][10], 0x299);
            model = i + 8;
            obj->model[model] = ModelRead3(13, 0x299);
            Hu3DModelPosSet(obj->model[model], 0.0f, 0.0f, 0.0f);
            Hu3DModelRotSet(obj->model[model], 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(obj->model[model], 1.0f, 1.0f, 1.0f);
            Hu3DModelAttrChange(obj->model[model], HU3D_ATTR_DISPOFF, 0);
        }
    }
    obj->func = bobOmbBarrage_ModelsMain;
}

// Scrolls the texture of the third field model.
void bobOmbBarrage_ModelsMain(omObjData *obj) {
    Hu3DModelTexScrollSet(obj->model[2], bobOmbBarrage_WaterScrollX, bobOmbBarrage_WaterScrollY, 32, 32);
    bobOmbBarrage_WaterScrollX += 0.02f;
    bobOmbBarrage_WaterScrollY += 0.09f;
}

// Does nothing.
void bobOmbBarrage_EmptyMain(omObjData *obj) {
}

// Starts the object that does nothing.
void bobOmbBarrage_EmptyInit(omObjData *obj) {
    obj->func = bobOmbBarrage_EmptyMain;
}

// Adds the object that does nothing.
omObjData *bobOmbBarrage_EmptyCreate(void) {
    omObjData *obj = omAddObj(6, 16, 0, -1, bobOmbBarrage_EmptyInit);

    bobOmbBarrage_EmptyInit(obj);
    return obj;
}

// Adds the object that runs the players.
omObjData *bobOmbBarrage_PlayersCreate(void) {
    omObjData *obj = omAddObj(6, 16, 0, -1, bobOmbBarrage_PlayersInit);

    bobOmbBarrage_PlayersInit(obj);
    bobOmbBarrage_ReadyClear();
    bobOmbBarrage_MotionClear();
    return obj;
}

// Sets up the four players and the bombs.
void bobOmbBarrage_PlayersInit(omObjData *obj) {
    BarrageBomb *bomb;
    void *data;
    s32 player;
    s32 i;
    s32 j;
    s16 model;
    s16 motion;

    for (i = 0; i < 4; i++) {
        bobOmbBarrage_CurPlayerNo = i;
        player = bobOmbBarrage_PlayerNoGet(i);
        bobOmbBarrage_CurPlayer = &bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo];
        bobOmbBarrage_CurPlayer->character = gPlayers[player].character;
        bobOmbBarrage_CurPlayer->port = gPlayers[player].port;
        switch (gPlayers[player].cpu_difficulty) {
            case 0:
                bobOmbBarrage_CurPlayer->level = 0;
                break;
            case 1:
                bobOmbBarrage_CurPlayer->level = 1;
                break;
            case 2:
                bobOmbBarrage_CurPlayer->level = 2;
                break;
            default:
                bobOmbBarrage_CurPlayer->level = 3;
                break;
        }
        bobOmbBarrage_CurPlayer->isComputer = gPlayers[player].flags & PLAYER_IS_CPU;
        bobOmbBarrage_CurPlayer->work.result = (bobOmbBarrage_CurPlayerNo == 0) ? 1 : -1;
        bobOmbBarrage_CurPlayer->work.time = 0;
        bobOmbBarrage_CurPlayer->work.unk08 = 0;
        bobOmbBarrage_CurPlayer->work.state = BARRAGE_PLAYER_IDLE;
        model = bobOmbBarrage_Objects.models->model[bobOmbBarrage_CurPlayerNo + 4];
        HuVecCopy3F(&bobOmbBarrage_CurPlayer->pos, &bobOmbBarrage_StartPlaces[bobOmbBarrage_CurPlayerNo].pos);
        HuVecCopyXYZ(&bobOmbBarrage_CurPlayer->speed, 0.0f, 0.0f, 0.0f);
        bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle = bobOmbBarrage_CurPlayer->rotY = 0.0f;
        Hu3DModelPosSet(model, bobOmbBarrage_CurPlayer->pos.x, bobOmbBarrage_CurPlayer->pos.y, bobOmbBarrage_CurPlayer->pos.z);
        Hu3DModelRotSet(model, 0.0f, bobOmbBarrage_CurPlayer->rotY, 0.0f);
        Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
        if (i != 0) {
            model = bobOmbBarrage_Objects.models->model[bobOmbBarrage_CurPlayerNo + 8];
            Hu3DModelPosSet(model, bobOmbBarrage_CurPlayer->pos.x, bobOmbBarrage_CurPlayer->pos.y, bobOmbBarrage_CurPlayer->pos.z);
            Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
        }
        bobOmbBarrage_CurPlayer->stick.mode = 1;
        bobOmbBarrage_CurPlayer->stick.x = bobOmbBarrage_CurPlayer->stick.y = 0.0f;
        bobOmbBarrage_CurPlayer->stick.time = 0;
        bobOmbBarrage_CurPlayer->stick.length = 16;
        if (i == 0) {
            bobOmbBarrage_CurPlayer->work.heldBomb = 1;
            bobOmbBarrage_CurPlayer->work.newBomb = 0;
            bobOmbBarrage_CurPlayer->work.hitTime = 0;
            bobOmbBarrage_DustTimer = 0;
            bobOmbBarrage_DustNo = 0;
            for (j = 0; j < 10; j++) {
                bobOmbBarrage_CurPlayer->work.u.dust[j] = model = ModelRead3(0x220007, 0x299);
                Hu3DModelPosSet(model, 0.0f, -20.0f, 0.0f);
                Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
                Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
                Hu3DModelTaskModeSet(model, 0x800);
                Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, 0);
            }
        } else {
            bobOmbBarrage_CurPlayer->work.heldBomb = -1;
            bobOmbBarrage_CurPlayer->work.newBomb = 0;
            for (j = 0; j < 2; j++) {
                bomb = &bobOmbBarrage_CurPlayer->work.u.bombs[j];
                bomb->state = BARRAGE_BOMB_WAIT;
                bomb->fuse = 0;
                bomb->time = 0;
                HuVecCopyXYZ(&bomb->pos, bobOmbBarrage_CurPlayer->pos.x + 100.0f, bobOmbBarrage_CurPlayer->pos.y, bobOmbBarrage_CurPlayer->pos.z + 140.0f);
                HuVecCopyXYZ(&bomb->speed, 0.0f, 0.0f, 0.0f);
                if (i != 1) {
                    model = Hu3DModelLink(bobOmbBarrage_Players[1].work.u.bombs[0].model);
                } else {
                    model = ModelRead3(0x1C0000, 0x689);
                }
                bomb->model = model;
                Hu3DModelPosSet(model, bomb->pos.x, bomb->pos.y, bomb->pos.z);
                Hu3DModelRotSet(model, 0.0f, 180.0f, 0.0f);
                Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
                Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                Hu3DModelTaskModeSet(model, 0x800);
                Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
                model = ModelRead3(0x1C0000, 0x689);
                bomb->heldModel = model;
                motion = ModelRead3(0x1C0002, 0x299);
                Hu3DModelPosSet(model, bomb->pos.x, bomb->pos.y, bomb->pos.z);
                Hu3DModelRotSet(model, 0.0f, 180.0f, 0.0f);
                Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
                Hu3DMotionCopy(model, motion);
                Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                Hu3DModelTaskModeSet(model, 0x800);
                Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                if (i != 1 && j != 0) {
                    model = Hu3DModelLink(bobOmbBarrage_Players[1].work.u.bombs[0].shadowModel);
                } else {
                    model = ModelRead3(13, 0x299);
                }
                bomb->shadowModel = model;
                Hu3DModelPosSet(model, bomb->pos.x, bomb->pos.y, bomb->pos.z);
                Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
                Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
                Hu3DModelTaskModeSet(model, 0x800);
                Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
                if (i != 1 && j != 0) {
                    model = Hu3DModelLink(bobOmbBarrage_Players[1].work.u.bombs[0].blastModel);
                } else {
                    model = ModelRead3(0x220005, 0x299);
                }
                bomb->blastModel = model;
                Hu3DModelPosSet(model, bomb->pos.x, bomb->pos.y, bomb->pos.z);
                Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
                Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
                Hu3DModelTaskModeSet(model, 0x800);
                Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                HmfModelObjAttrSet(model, 0x70000000, 0x70000000);
                model = ModelRead3(0x220004, 0x299);
                bomb->smokeModel = model;
                Hu3DModelPosSet(model, 100.0f, 200.0f, 100.0f);
                Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
                Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
                Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, 0);
                data = DataRead(0x22000D);
                bomb->fuseAnim = HmfAnimCreate(HmfModelData[bomb->heldModel].hmf, data, 0, "c104_n0_DEF");
                DataClose(data);
                HmfAnimFlagSet(bomb->fuseAnim, HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
                Hu3DModelRemakeStatic(bomb->heldModel);
            }
            bomb = &bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.u.bombs[0];
            bomb->state = BARRAGE_BOMB_LIE;
            HuVecCopyXYZ(&bomb->pos, bobOmbBarrage_CurPlayer->pos.x + 100.0f, bobOmbBarrage_CurPlayer->pos.y, bobOmbBarrage_CurPlayer->pos.z);
            Hu3DModelPosSet(bomb->model, bomb->pos.x, bomb->pos.y, bomb->pos.z);
            Hu3DModelAttrChange(bomb->model, HU3D_ATTR_DISPOFF, 0);
            Hu3DModelPosSet(bomb->shadowModel, bomb->pos.x, 200.0f, bomb->pos.z);
            Hu3DModelAttrChange(bomb->shadowModel, HU3D_ATTR_DISPOFF, 0);
        }
    }
    obj->func = bobOmbBarrage_PlayersMain;
}

// Runs the four players and starts the camera move.
void bobOmbBarrage_PlayersMain(omObjData *obj) {
    s32 i;

    for (i = 0; i < 4; i++) {
        bobOmbBarrage_PlayerUpdate(bobOmbBarrage_PlayerNoGet(i));
    }
    switch (bobOmbBarrage_GameState) {
        case BARRAGE_GAME_LOAD:
            break;
        case BARRAGE_GAME_READY: {
            Vec from = { 0.0f, 500.0f, 477.2727f };
            Vec to = { 0.0f, 1100.0f, 1050.0f };

            bobOmbBarrage_ReadyTimer++;
            if (bobOmbBarrage_ReadyTimer > 160) {
                bobOmbBarrage_GameState = BARRAGE_GAME_CAMERA;
                bobOmbBarrage_CameraMoveStart(&from, &to, 60, 1);
            }
            break;
        }
    }
}

// Chooses who controls one player in this state of the game.
void bobOmbBarrage_PlayerUpdate(s32 index) {
    s32 i;

    bobOmbBarrage_CurPlayerNo = index;
    bobOmbBarrage_CurPlayer = &bobOmbBarrage_Players[index];
    switch (bobOmbBarrage_GameState) {
        case BARRAGE_GAME_LOAD:
        case BARRAGE_GAME_FADE_IN:
            break;
        case BARRAGE_GAME_READY:
            if (bobOmbBarrage_CurPlayerNo == 0) {
                bobOmbBarrage_LoneDemo();
            } else {
                bobOmbBarrage_TeamDemo();
            }
            for (i = 0; i < 4; i++) {
                if (bobOmbBarrage_Ready[i].isReady == 0) {
                    break;
                }
            }
            if (i == 4) {
                bobOmbBarrage_GameState = BARRAGE_GAME_CAMERA;
            }
            break;
        case BARRAGE_GAME_CAMERA:
        case BARRAGE_GAME_START:
            if (bobOmbBarrage_CurPlayerNo == 0) {
                bobOmbBarrage_LoneDemo();
            } else {
                bobOmbBarrage_TeamDemo();
            }
            break;
        case BARRAGE_GAME_PLAY:
            if (bobOmbBarrage_CurPlayerNo == 0) {
                if (bobOmbBarrage_CurPlayer->isComputer != 0) {
                    bobOmbBarrage_LoneCom();
                } else {
                    bobOmbBarrage_LonePad();
                }
            } else if (bobOmbBarrage_CurPlayer->isComputer != 0) {
                bobOmbBarrage_TeamCom();
            } else {
                bobOmbBarrage_TeamPad();
            }
            break;
        case BARRAGE_GAME_STOP:
        case BARRAGE_GAME_TIME_UP:
        case BARRAGE_GAME_LONE_HIT:
        case BARRAGE_GAME_FINISH:
        case BARRAGE_GAME_WIN:
        case BARRAGE_GAME_RESULT:
        default:
            if (bobOmbBarrage_CurPlayerNo == 0) {
                bobOmbBarrage_LoneDemo();
            } else {
                bobOmbBarrage_TeamDemo();
            }
            break;
    }
}

// Moves the lone player and shows their hit.
void bobOmbBarrage_LoneMove(f32 x, f32 y, s32 button) {
    Vec pos;
    Vec offset;
    Vec speed;
    Vec rot;
    Vec normal;
    Vec bounce;
    Vec part;
    BarrageBomb *bomb;
    s32 i;
    s32 j;
    s16 player;
    s16 model;
    s16 motion;
    f32 rate;
    f32 size;
    f32 scale;
    f32 dist;
    f32 length;
    f32 height;

    player = bobOmbBarrage_PlayerNoGet(0);
    if (bobOmbBarrage_CurPlayer->work.heldBomb == 0) {
        speed.x = speed.y = 0.0f;
        x = y = 0.0f;
        switch (bobOmbBarrage_CurPlayer->work.state) {
            case BARRAGE_PLAYER_IDLE:
                bobOmbBarrage_CurPlayer->work.time++;
                if (bobOmbBarrage_CurPlayer->work.time > 30) {
                    bobOmbBarrage_CurPlayer->work.state = BARRAGE_PLAYER_LONE_HIT;
                    CharFXPlayPlayer(0x111, player);
                    omVibrate(player, 20, 0, 20);
                    bobOmbBarrage_CurPlayer->work.time = 0;
                    model = bobOmbBarrage_Objects.models->model[4];
                    Hu3DMotionCopy(model, bobOmbBarrage_CurPlayer->motions[6]);
                    Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                    bobOmbBarrage_JumpStart(200.0f, 30);
                    Hu3DExplodeSpinAngle = 0.0f;
                    bobOmbBarrage_FuseAngle = 0.0f;
                    for (i = 1; i < 4; i++) {
                        bobOmbBarrage_Players[i].work.state = BARRAGE_PLAYER_STAND;
                        Hu3DMotionCopy(bobOmbBarrage_Objects.models->model[i + 4], bobOmbBarrage_Players[i].motions[0]);
                        for (j = 0; j < 2; j++) {
                            bomb = &bobOmbBarrage_Players[i].work.u.bombs[j];
                            if (bobOmbBarrage_Players[i].work.heldBomb == j) {
                                Hu3DModelAttrChange(bomb->model, HU3D_ATTR_HOOK, 0);
                            }
                            bomb->state = BARRAGE_BOMB_OFF;
                            Hu3DModelAttrChange(bomb->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrChange(bomb->heldModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrChange(bomb->shadowModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrChange(bomb->blastModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrChange(bomb->smokeModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                        }
                    }
                    i = 1;
                    bomb = &bobOmbBarrage_Players[1].work.u.bombs[0];
                    HuAudFXPlay(0x1AE);
                    Hu3DModelAttrChange(bobOmbBarrage_Players[i].work.u.bombs[0].blastModel, HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelPosSet(bobOmbBarrage_Players[i].work.u.bombs[0].blastModel, bobOmbBarrage_Players[0].pos.x, bobOmbBarrage_Players[0].pos.y - 220.0f, bobOmbBarrage_Players[0].pos.z);
                    Hu3DModelRotSet(bobOmbBarrage_Players[i].work.u.bombs[0].blastModel, 0.0f, 0.0f, 0.0f);
                    Hu3DModelScaleSet(bobOmbBarrage_Players[i].work.u.bombs[0].blastModel, 4.0f, 4.0f, 4.0f);
                    Hu3DMotionSpeedSet(bobOmbBarrage_Players[i].work.u.bombs[0].blastModel, 1.0f);
                    Hu3DMotionTimeSet(bobOmbBarrage_Players[i].work.u.bombs[0].blastModel, 0.0f);
                }
                break;
            case BARRAGE_PLAYER_LONE_HIT:
                model = bobOmbBarrage_Objects.models->model[3];
                bobOmbBarrage_FuseAngle += 8.0f;
                if (bobOmbBarrage_FuseAngle > 360.0f) {
                    bobOmbBarrage_FuseAngle -= 360.0f;
                    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    bobOmbBarrage_Players[0].work.state = BARRAGE_PLAYER_LONE_OUT;
                    bobOmbBarrage_Players[0].work.result = 2;
                }
                rate = bobOmbBarrage_FuseAngle / 360.0f;
                size = 1.0f - kmc_sqrtf(rate * 0.5f);
                if (size < 0.0f) {
                    size = 0.0f;
                }
                scale = rate + 1.0f;
                Hu3DModelExplodeSet(model, size, scale, 2);
                Hu3DExplodeSpinAngle += 37.0f;
                Hu3DExplodeSpinAngle -= (s16) (Hu3DExplodeSpinAngle / 360.0f) * 360.0f;
                break;
            case BARRAGE_PLAYER_LONE_OUT:
                break;
        }
    }
    if (bobOmbBarrage_Players[0].work.heldBomb != 0) {
        HuVecCopy3F(&pos, &bobOmbBarrage_CurPlayer->pos);
        HuVecCopy3F(&speed, &bobOmbBarrage_CurPlayer->speed);
        speed.x += x * 0.02f;
        speed.z += y * 0.02f;
        offset.x = (pos.x + speed.x) * 0.68 - 0.0;
        offset.z = pos.z - speed.z - -120.0f;
        dist = offset.x * offset.x + offset.z * offset.z;
        if (dist > 280900.0f) {
            normal.x = offset.x;
            normal.z = offset.z;
            bounce.x = speed.x;
            bounce.z = -speed.z;
            dist = (normal.x * bounce.x + normal.z * bounce.z) / (normal.x * normal.x + normal.z * normal.z);
            part.x = dist * normal.x;
            part.z = dist * normal.z;
            bounce.x -= 2.0f * part.x;
            bounce.z -= 2.0f * part.z;
            speed.x = bounce.x * 0.89;
            speed.z = -bounce.z * 0.89;
        }
        speed.x *= 0.89f;
        speed.z *= 0.89f;
        speed.y = 0.0f;
        length = HuVecGetLength3F(&speed);
        if (length > 20.0f) {
            speed.x = speed.x * 20.0f / length;
            speed.z = speed.z * 20.0f / length;
        }
        offset.x = (pos.x + speed.x) * 0.68 - 0.0;
        offset.z = pos.z - speed.z - -120.0f;
        dist = offset.x * offset.x + offset.z * offset.z;
        if (dist <= 280900.0f) {
            bobOmbBarrage_CurPlayer->pos.x += speed.x;
            bobOmbBarrage_CurPlayer->pos.z -= speed.z;
        } else {
            dist = kmc_sqrtf(speed.x * speed.x + speed.z * speed.z) * 0.5f;
            bobOmbBarrage_CurPlayer->pos.x += (pos.x < 0.0f) ? dist : -dist;
            bobOmbBarrage_CurPlayer->pos.z += (pos.z < 0.0f) ? dist : -dist;
        }
        HuVecCopy3F(&bobOmbBarrage_CurPlayer->speed, &speed);
        if ((x != 0.0f) | (y != 0.0f)) {
            if (bobOmbBarrage_DustTimer > 6) {
                model = bobOmbBarrage_CurPlayer->work.u.dust[bobOmbBarrage_DustNo];
                Hu3DModelPosSet(model, bobOmbBarrage_Players[0].pos.x, -20.0f, bobOmbBarrage_Players[0].pos.z);
                Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
                Hu3DMotionSpeedSet(model, 0.3f);
                Hu3DMotionTimeSet(model, 0.0f);
                // Bug in the game: dust[10] does not exist, so once in 11 times this uses other data as a model number.
                if (bobOmbBarrage_DustNo == 10) {
                    bobOmbBarrage_DustNo = 0;
                } else {
                    bobOmbBarrage_DustNo++;
                }
                bobOmbBarrage_DustTimer = 0;
            } else {
                bobOmbBarrage_DustTimer++;
            }
        }
    }
    for (j = 0; j < 10; j++) {
        model = bobOmbBarrage_CurPlayer->work.u.dust[j];
        if (Hu3DMotionTimeGet(model) >= Hu3DModelMotionMaxTimeGet(model)) {
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
    height = 0.0f;
    HuVecCopyXYZ(&rot, 0.0f, 0.0f, 0.0f);
    switch (bobOmbBarrage_LoneMotion.mode) {
        case 0:
            if (bobOmbBarrage_LoneMotion.length >= bobOmbBarrage_LoneMotion.time) {
                bobOmbBarrage_TurnUpdate();
                bobOmbBarrage_LoneMotion.time++;
            } else {
                bobOmbBarrage_LoneMotion.mode = -1;
                Hu3DMotionCopy(bobOmbBarrage_Objects.models->model[4], bobOmbBarrage_Players[0].motions[0]);
            }
            break;
        case 1:
            if (bobOmbBarrage_LoneMotion.length >= bobOmbBarrage_LoneMotion.time) {
                bobOmbBarrage_JumpUpdate();
                bobOmbBarrage_LoneMotion.time++;
                height = bobOmbBarrage_LoneMotion.height;
                rot.y = 0.0f;
            } else {
                bobOmbBarrage_LoneMotion.mode = 2;
                height = bobOmbBarrage_LoneMotion.height = -80.0f;
                bobOmbBarrage_LoneMotion.time = 0;
                bobOmbBarrage_LoneMotion.length = 10;
                model = bobOmbBarrage_Objects.models->model[4];
                motion = bobOmbBarrage_Players[0].motions[5];
                Hu3DMotionCopy(model, motion);
                Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                HuAudFXPlayPlayerChecked(0x1B0, 0);
                Hu3DModelAttrChange(bobOmbBarrage_Players[1].work.u.bombs[0].smokeModel, HU3D_ATTR_DISPOFF, 0);
                Hu3DModelPosSet(bobOmbBarrage_Players[1].work.u.bombs[0].smokeModel, bobOmbBarrage_CurPlayer->pos.x, bobOmbBarrage_CurPlayer->pos.y + -80.0f, bobOmbBarrage_CurPlayer->pos.z);
                Hu3DMotionTimeSet(bobOmbBarrage_Players[1].work.u.bombs[0].smokeModel, 0.0f);
            }
            break;
        case 2:
            if (bobOmbBarrage_LoneMotion.length >= bobOmbBarrage_LoneMotion.time) {
                bobOmbBarrage_LoneMotion.time++;
                bobOmbBarrage_LoneMotion.height = 0.0f;
                bobOmbBarrage_CurPlayer->pos.y = -100.0f;
            } else {
                i = 1;
                if (Hu3DMotionTimeGet(bobOmbBarrage_Players[i].work.u.bombs[0].smokeModel) >= Hu3DModelMotionMaxTimeGet(bobOmbBarrage_Players[i].work.u.bombs[0].smokeModel)) {
                    Hu3DModelAttrChange(bobOmbBarrage_Players[i].work.u.bombs[0].smokeModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                    bobOmbBarrage_LoneMotion.mode = -1;
                }
            }
            break;
    }
    model = bobOmbBarrage_Objects.models->model[4];
    Hu3DModelPosSet(model, bobOmbBarrage_CurPlayer->pos.x, bobOmbBarrage_CurPlayer->pos.y + height, bobOmbBarrage_CurPlayer->pos.z);
    Hu3DModelRotSet(model, rot.x + 0.0f, bobOmbBarrage_CurPlayer->rotY + rot.y, rot.z + 0.0f);
    Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
    model = bobOmbBarrage_Objects.models->model[3];
    Hu3DModelPosSet(model, bobOmbBarrage_CurPlayer->pos.x, bobOmbBarrage_CurPlayer->pos.y, bobOmbBarrage_CurPlayer->pos.z);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
}

// The lone player outside of the game itself.
void bobOmbBarrage_LoneDemo(void) {
    BarrageStick *stick = &bobOmbBarrage_Players[0].stick;

    switch (stick->mode) {
        case 0:
        case 1:
            bobOmbBarrage_LoneMove(0.0f, 0.0f, 0);
            break;
        case 3:
            if (stick->length < stick->time) {
                stick->mode = 1;
                stick->time = 0;
                stick->length = 20;
                stick->x = stick->y = 0.0f;
            }
            bobOmbBarrage_LoneMove(stick->x, stick->y, 0);
            break;
        default:
            bobOmbBarrage_LoneCom();
            break;
    }
    stick->time++;
}

// Passes the controller on to the lone player.
void bobOmbBarrage_LonePad(void) {
    s32 port = gPlayers[bobOmbBarrage_PlayerNoGet(0)].port;
    u16 *button = &HuPadBtn[port];

    bobOmbBarrage_LoneMove(HuPadStkX[port], HuPadStkY[port], *button);
}

// The lone player as a computer player.
void bobOmbBarrage_LoneCom(void) {
    BarrageStick *stick = &bobOmbBarrage_Players[0].stick;
    f32 angle;
    f32 power;

    switch (stick->mode) {
        case 0:
            bobOmbBarrage_LoneMove(0.0f, 0.0f, 0);
            return;
        case 1:
            if (stick->length < stick->time) {
                stick->time = 0;
                stick->length = bobOmbBarrage_Random() * 30.0f + 10.0f;
                stick->mode = 3;
                angle = bobOmbBarrage_Random() * 360.0f;
                power = bobOmbBarrage_LoneComPowerMin[bobOmbBarrage_CurPlayer->level] + bobOmbBarrage_LoneComPowerRange[bobOmbBarrage_CurPlayer->level] * bobOmbBarrage_Random();
                stick->x = power * sindf(angle);
                stick->y = power * cosdf(angle);
            }
            bobOmbBarrage_LoneMove(0.0f, 0.0f, 0);
            break;
        case 3:
            if (stick->length < stick->time) {
                stick->time = 0;
                stick->length = bobOmbBarrage_LoneComStickRange[bobOmbBarrage_CurPlayer->level] * bobOmbBarrage_Random() + bobOmbBarrage_LoneComStickMin[bobOmbBarrage_CurPlayer->level];
                if (stick->length < 20) {
                    stick->length = 0;
                } else {
                    stick->length -= 20;
                }
                stick->mode = 1;
                stick->x = stick->y = 0.0f;
            }
            bobOmbBarrage_LoneMove(stick->x, stick->y, 0);
            break;
        default:
            bobOmbBarrage_LoneMove(0.0f, 0.0f, 0);
            break;
    }
    stick->time++;
}

// Lets the lone player walk in a direction for some frames.
void bobOmbBarrage_LoneStickSet(Vec *dir, f32 power, s32 length) {
    s32 player = 0;
    f32 scale;

    bobOmbBarrage_Players[player].stick.mode = 3;
    bobOmbBarrage_Players[player].stick.length = length;
    bobOmbBarrage_Players[player].stick.time = 0;
    scale = power * (1.0f / HuVecGetLength3F(dir));
    bobOmbBarrage_Players[player].stick.x = scale * dir->x;
    bobOmbBarrage_Players[player].stick.y = scale * dir->y;
}

// A player of the team outside of the game itself.
void bobOmbBarrage_TeamDemo(void) {
    Vec offset;
    BarrageBomb *bomb;
    s32 i;
    s16 model;
    f32 angle;
    f32 length;
    f32 start;
    f32 frame;
    f32 throwAngle;
    f32 power;
    f32 aim;

    aim = bobOmbBarrage_CurPlayer->nextAngle;
    bobOmbBarrage_CurPlayer->angle = aim;
    angle = aim;
    model = bobOmbBarrage_Objects.models->model[bobOmbBarrage_CurPlayerNo + 4];
    switch (bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state) {
        case BARRAGE_PLAYER_WAIT_BOMB:
            if (bobOmbBarrage_Ready[bobOmbBarrage_CurPlayerNo].isReady == 0) {
                bobOmbBarrage_Ready[bobOmbBarrage_CurPlayerNo].isReady = 1;
                bobOmbBarrage_TeamCom();
                return;
            }
            break;
        case BARRAGE_PLAYER_HOLD:
            angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle;
            bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state = BARRAGE_PLAYER_AIM_START;
            bobOmbBarrage_CurPlayer->stick.time = 0;
            bobOmbBarrage_CurPlayer->stick.length = bobOmbBarrage_DemoStick[bobOmbBarrage_CurPlayerNo];
            bobOmbBarrage_CurPlayer->comPower = bobOmbBarrage_DemoPower[bobOmbBarrage_CurPlayerNo];
            Hu3DMotionTimeSet(model, 0.0f);
            break;
        case BARRAGE_PLAYER_AIM_START:
        case BARRAGE_PLAYER_AIM:
            angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle;
            length = Hu3DModelMotionMaxTimeGet(bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].motions[10]);
            start = 8.0f;
            power = bobOmbBarrage_CurPlayer->comPower;
            if (bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state != BARRAGE_PLAYER_AIM_START) {
                if (bobOmbBarrage_CurPlayer->stick.time > bobOmbBarrage_CurPlayer->stick.length) {
                    power = 0.09f;
                    bobOmbBarrage_LoneStickSet(&bobOmbBarrage_DemoThrows[bobOmbBarrage_CurPlayerNo].dir, bobOmbBarrage_DemoThrows[bobOmbBarrage_CurPlayerNo].power, bobOmbBarrage_DemoThrows[bobOmbBarrage_CurPlayerNo].length);
                    bobOmbBarrage_TurnStart(bobOmbBarrage_DemoTurns[bobOmbBarrage_CurPlayerNo].from, bobOmbBarrage_DemoTurns[bobOmbBarrage_CurPlayerNo].to, bobOmbBarrage_DemoTurns[bobOmbBarrage_CurPlayerNo].length);
                    Hu3DMotionCopy(bobOmbBarrage_Objects.models->model[4], bobOmbBarrage_Players[0].motions[1]);
                } else {
                    bobOmbBarrage_CurPlayer->stick.time++;
                }
            }
            if (power < 0.1f && bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state != BARRAGE_PLAYER_AIM_START) {
                bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state = BARRAGE_PLAYER_THROW;
                bobOmbBarrage_CurPlayer->power -= ((power - 0.1f) * 1.1111112f * 0.9f + 0.1f) * 5.0f;
                throwAngle = bobOmbBarrage_CurPlayer->nextAngle;
                bomb = &bobOmbBarrage_CurPlayer->work.u.bombs[bobOmbBarrage_CurPlayer->work.heldBomb];
                bobOmbBarrage_CurPlayer->work.heldBomb = -1;
                Hu3DModelAttrChange(bomb->heldModel, HU3D_ATTR_HOOK, 0);
                Hu3DMotionShiftSet(model, Hu3DModelMotionGet(bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].motions[11]), 0, 8, 0);
                bomb->state = BARRAGE_BOMB_FLY;
                HuVecCopy3F(&bomb->pos, &bobOmbBarrage_CurPlayer->pos);
                bomb->pos.y = bobOmbBarrage_CurPlayer->pos.y + 100.0f;
                bomb->pos.z = bobOmbBarrage_CurPlayer->pos.z - 50.0f;
                bomb->speed.x = -bobOmbBarrage_CurPlayer->power * 10.0f * cosdf(throwAngle);
                bomb->speed.z = bobOmbBarrage_CurPlayer->power * 10.0f * sindf(throwAngle);
                bomb->speed.y = bobOmbBarrage_CurPlayer->power * 1.5f * 10.0f;
                Hu3DModelAttrChange(bomb->shadowModel, HU3D_ATTR_DISPOFF, 0);
                Hu3DMotionTimeSet(model, 0.0f);
            } else if (power > 0.1f) {
                bobOmbBarrage_CurPlayer->work.state = BARRAGE_PLAYER_AIM;
                bobOmbBarrage_CurPlayer->power = ((power - 0.1f) * 1.1111112f * 0.9f + 0.1f) * 5.0f;
                offset.x = bobOmbBarrage_Players[0].pos.x - bobOmbBarrage_CurPlayer->pos.x;
                offset.z = bobOmbBarrage_Players[0].pos.z - bobOmbBarrage_CurPlayer->pos.z;
                aim = atan2df(offset.x, offset.z);
                if (aim < 0.0f) {
                    aim += 360.0f;
                }
                aim += 90.0f;
                if (aim > 360.0f) {
                    aim -= 360.0f;
                }
                if ((aim >= 180.0f) & (aim < 360.0f)) {
                    bobOmbBarrage_CurPlayer->nextAngle = bobOmbBarrage_CurPlayer->angle = aim;
                    angle = bobOmbBarrage_CurPlayer->angle = aim;
                } else {
                    angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle;
                }
                frame = (length - start) * power + start;
                Hu3DMotionTimeSet(model, frame);
            }
            break;
        default:
            bobOmbBarrage_TeamCom();
            return;
    }
    model = bobOmbBarrage_Objects.models->model[bobOmbBarrage_CurPlayerNo + 4];
    angle -= 90.0f;
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    Hu3DModelPosSet(model, bobOmbBarrage_CurPlayer->pos.x, bobOmbBarrage_CurPlayer->pos.y, bobOmbBarrage_CurPlayer->pos.z);
    Hu3DModelRotSet(model, 0.0f, angle, 0.0f);
    Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
    for (i = 0; i < 2; i++) {
        bobOmbBarrage_BombMain(i);
        bobOmbBarrage_CurPlayer->work.u.bombs[i].fuse = 0;
    }
}

// A player of the team aims and throws with the controller.
void bobOmbBarrage_TeamPad(void) {
    BarrageBomb *bomb;
    s32 i;
    s32 port;
    s32 held;
    s16 model;
    f32 angle;
    f32 x;
    f32 y;
    f32 aim;
    f32 length;
    f32 start;
    f32 frame;
    f32 throwAngle;
    f32 power;

    port = gPlayers[bobOmbBarrage_PlayerNoGet(bobOmbBarrage_CurPlayerNo)].port;
    x = HuPadStkX[port];
    y = HuPadStkY[port];
    angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle;
    power = kmc_sqrtf(x * x + y * y) * 0.010101525f;
    aim = atan2df(y, x);
    if (aim < 0.0f) {
        aim += 360.0f;
    }
    model = bobOmbBarrage_Objects.models->model[bobOmbBarrage_CurPlayerNo + 4];
    switch (bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state) {
        case BARRAGE_PLAYER_HOLD:
            if (power > 0.1f) {
                if ((aim > 180.0f) & (aim < 360.0f)) {
                    bobOmbBarrage_CurPlayer->nextAngle = bobOmbBarrage_CurPlayer->angle = aim;
                    angle = aim;
                    bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state = BARRAGE_PLAYER_AIM_START;
                }
            } else {
                angle = bobOmbBarrage_CurPlayer->nextAngle = bobOmbBarrage_CurPlayer->angle = aim = 270.0f;
            }
            Hu3DMotionTimeSet(model, 0.0f);
            break;
        case BARRAGE_PLAYER_AIM_START:
        case BARRAGE_PLAYER_AIM:
            angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle;
            length = Hu3DModelMotionMaxTimeGet(bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].motions[10]);
            start = 8.0f;
            if (power < 0.1f && bobOmbBarrage_CurPlayer->work.state != BARRAGE_PLAYER_AIM_START) {
                bobOmbBarrage_CurPlayer->work.state = BARRAGE_PLAYER_THROW;
                HuAudFXPlayPlayerChecked(0x1B1, bobOmbBarrage_CurPlayerNo);
                bobOmbBarrage_CurPlayer->power -= ((power - 0.1f) * 1.1111112f * 0.9f + 0.1f) * 5.0f;
                throwAngle = bobOmbBarrage_CurPlayer->nextAngle;
                held = bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.heldBomb;
                bomb = &bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.u.bombs[held];
                bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.heldBomb = -1;
                Hu3DModelAttrChange(bomb->heldModel, HU3D_ATTR_HOOK, 0);
                Hu3DMotionShiftSet(model, Hu3DModelMotionGet(bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].motions[11]), 0, 8, 0);
                bomb->state = BARRAGE_BOMB_FLY;
                HuVecCopy3F(&bomb->pos, &bobOmbBarrage_CurPlayer->pos);
                bomb->pos.y = bobOmbBarrage_CurPlayer->pos.y + 100.0f;
                bomb->pos.z = bobOmbBarrage_CurPlayer->pos.z - 50.0f;
                bomb->speed.x = -bobOmbBarrage_CurPlayer->power * 10.0f * cosdf(throwAngle);
                bomb->speed.z = bobOmbBarrage_CurPlayer->power * 10.0f * sindf(throwAngle);
                bomb->speed.y = bobOmbBarrage_CurPlayer->power * 1.5f * 10.0f;
                Hu3DModelAttrChange(bomb->shadowModel, HU3D_ATTR_DISPOFF, 0);
                Hu3DMotionTimeSet(model, 0.0f);
            } else if (power > 0.1f) {
                bobOmbBarrage_CurPlayer->work.state = BARRAGE_PLAYER_AIM;
                bobOmbBarrage_CurPlayer->power = ((power - 0.1f) * 1.1111112f * 0.9f + 0.1f) * 5.5f;
                if ((aim >= 180.0f) & (aim < 360.0f)) {
                    bobOmbBarrage_CurPlayer->nextAngle = bobOmbBarrage_CurPlayer->angle = aim;
                    angle = bobOmbBarrage_CurPlayer->angle = aim;
                } else {
                    angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle;
                }
                frame = (length - start) * power + start;
                Hu3DMotionTimeSet(model, frame);
            } else {
                bobOmbBarrage_CurPlayer->work.state = BARRAGE_PLAYER_AIM_START;
                Hu3DMotionTimeSet(model, 0.0f);
            }
            break;
        case BARRAGE_PLAYER_IDLE:
        case BARRAGE_PLAYER_WAIT_BOMB:
        case BARRAGE_PLAYER_WIN_START:
        case BARRAGE_PLAYER_WIN:
        case BARRAGE_PLAYER_STOP:
        case BARRAGE_PLAYER_STOPPED:
        case BARRAGE_PLAYER_PICK_UP:
        case BARRAGE_PLAYER_LIFT:
        case BARRAGE_PLAYER_THROW:
        case BARRAGE_PLAYER_BURNED:
            bobOmbBarrage_TeamCom();
            return;
    }
    model = bobOmbBarrage_Objects.models->model[bobOmbBarrage_CurPlayerNo + 4];
    angle -= 90.0f;
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    Hu3DModelPosSet(model, bobOmbBarrage_CurPlayer->pos.x, bobOmbBarrage_CurPlayer->pos.y, bobOmbBarrage_CurPlayer->pos.z);
    Hu3DModelRotSet(model, 0.0f, angle, 0.0f);
    Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
    for (i = 0; i < 2; i++) {
        bobOmbBarrage_BombMain(i);
    }
}

// A player of the team as a computer player, and the motions that all share.
void bobOmbBarrage_TeamCom(void) {
    Vec offset;
    BarrageBomb *bomb;
    s32 held;
    s32 i;
    s16 model;
    s16 motion;
    f32 angle;
    f32 aim;
    f32 length;
    f32 start;
    f32 frame;
    f32 swing;
    f32 throwAngle;
    f32 power;

    angle = 180.0f;
    bobOmbBarrage_PlayerNoGet(bobOmbBarrage_CurPlayerNo);
    if (bobOmbBarrage_CurPlayer->isComputer == 0) {
        angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle;
    }
    model = bobOmbBarrage_Objects.models->model[bobOmbBarrage_CurPlayerNo + 4];
    switch (bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state) {
        case BARRAGE_PLAYER_IDLE:
            angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle;
            bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state = BARRAGE_PLAYER_WAIT_BOMB;
            break;
        case BARRAGE_PLAYER_WAIT_BOMB:
            angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle;
            for (held = 0; held < 2; held++) {
                bomb = &bobOmbBarrage_CurPlayer->work.u.bombs[held];
                if (bomb->state == BARRAGE_BOMB_LIE) {
                    bomb->state = BARRAGE_BOMB_PICKED_UP;
                    bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.newBomb = 1;
                    bobOmbBarrage_CurPlayer->work.heldBomb = held;
                    bobOmbBarrage_CurPlayer->work.state = BARRAGE_PLAYER_PICK_UP;
                    angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle = 180.0f;
                    Hu3DMotionShiftSet(model, Hu3DModelMotionGet(bobOmbBarrage_CurPlayer->motions[9]), 0, 8, 0);
                    break;
                }
            }
            break;
        case BARRAGE_PLAYER_PICK_UP:
            angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle;
            if (Hu3DMotionShiftTimeGet(model) == -1.0f && (s32) Hu3DMotionTimeGet(model) >= 15) {
                bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state = BARRAGE_PLAYER_LIFT;
                held = bobOmbBarrage_CurPlayer->work.heldBomb;
                bomb = &bobOmbBarrage_CurPlayer->work.u.bombs[held];
                Hu3DModelHookSet(bomb->model, model, "item_hook");
                Hu3DModelAttrChange(bomb->model, HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
                bomb->state = BARRAGE_BOMB_PICKED_UP;
            }
            break;
        case BARRAGE_PLAYER_LIFT:
            angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle;
            motion = bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].motions[9];
            if (bobOmbBarrage_MotionDoneCheck(model, motion) != 0) {
                motion = bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].motions[10];
                bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state = BARRAGE_PLAYER_HOLD;
                bobOmbBarrage_CurPlayer->stick.length = bobOmbBarrage_TeamComStickRange[bobOmbBarrage_CurPlayer->level] * bobOmbBarrage_Random() + bobOmbBarrage_TeamComStickMin[bobOmbBarrage_CurPlayer->level];
                bobOmbBarrage_CurPlayer->stick.time = 0;
                Hu3DMotionCopy(model, motion);
                held = bobOmbBarrage_CurPlayer->work.heldBomb;
                bomb = &bobOmbBarrage_CurPlayer->work.u.bombs[held];
                bomb->state = BARRAGE_BOMB_HELD;
                angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle = 270.0f;
                Hu3DModelAttrChange(bomb->model, HU3D_ATTR_HOOK, 0);
                Hu3DModelAttrChange(bomb->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelHookSet(bomb->heldModel, model, "item_hook");
                Hu3DModelAttrChange(bomb->heldModel, HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
                Hu3DModelAttrChange(bomb->heldModel, HU3D_ATTR_DISPOFF, 0);
            }
            break;
        case BARRAGE_PLAYER_HOLD:
            angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle;
            if (bobOmbBarrage_CurPlayer->stick.time > bobOmbBarrage_CurPlayer->stick.length) {
                bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state = BARRAGE_PLAYER_AIM_START;
                bobOmbBarrage_CurPlayer->stick.time = 0;
                bobOmbBarrage_CurPlayer->stick.length = bobOmbBarrage_Random() * 40.0f + 180.0f;
                bobOmbBarrage_CurPlayer->comPower = bobOmbBarrage_Random() * 0.8f + 0.1f;
            } else {
                bobOmbBarrage_CurPlayer->stick.time++;
            }
            Hu3DMotionTimeSet(model, 0.0f);
            break;
        case BARRAGE_PLAYER_AIM_START:
        case BARRAGE_PLAYER_AIM:
            angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle;
            length = Hu3DModelMotionMaxTimeGet(bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].motions[10]);
            start = 8.0f;
            power = bobOmbBarrage_CurPlayer->comPower;
            power += 0.1f - bobOmbBarrage_Random() * 0.05f;
            if (bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state != BARRAGE_PLAYER_AIM_START) {
                if (bobOmbBarrage_CurPlayer->stick.time < bobOmbBarrage_CurPlayer->stick.length) {
                    power = bobOmbBarrage_Random() * 0.1f;
                } else {
                    power = 1.0f;
                    bobOmbBarrage_CurPlayer->stick.time++;
                }
            }
            if (power < 0.1f && bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state != BARRAGE_PLAYER_AIM_START) {
                bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state = BARRAGE_PLAYER_THROW;
                HuAudFXPlayPlayerChecked(0x1B1, bobOmbBarrage_CurPlayerNo);
                bobOmbBarrage_CurPlayer->power -= ((power - 0.1f) * 1.1111112f * 0.9f + 0.1f) * 5.0f;
                if (bobOmbBarrage_Random() < 0.3f) {
                    swing = bobOmbBarrage_TeamComSwing1[bobOmbBarrage_CurPlayer->level] * (0.5f - bobOmbBarrage_Random());
                } else {
                    swing = bobOmbBarrage_TeamComSwing2[bobOmbBarrage_CurPlayer->level] * (0.5f - bobOmbBarrage_Random());
                }
                throwAngle = swing + bobOmbBarrage_CurPlayer->nextAngle;
                if (throwAngle > 360.0f) {
                    throwAngle -= 360.0f;
                } else if (throwAngle < 0.0f) {
                    throwAngle += 360.0f;
                }
                held = bobOmbBarrage_CurPlayer->work.heldBomb;
                bomb = &bobOmbBarrage_CurPlayer->work.u.bombs[held];
                bobOmbBarrage_CurPlayer->work.heldBomb = -1;
                Hu3DModelAttrChange(bomb->heldModel, HU3D_ATTR_HOOK, 0);
                Hu3DMotionShiftSet(model, Hu3DModelMotionGet(bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].motions[11]), 0, 8, 0);
                bomb->state = BARRAGE_BOMB_FLY;
                HuVecCopy3F(&bomb->pos, &bobOmbBarrage_CurPlayer->pos);
                bomb->pos.y = bobOmbBarrage_CurPlayer->pos.y + 100.0f;
                bomb->pos.z = bobOmbBarrage_CurPlayer->pos.z - 50.0f;
                bomb->speed.x = -bobOmbBarrage_CurPlayer->power * 10.0f * cosdf(throwAngle);
                bomb->speed.z = bobOmbBarrage_CurPlayer->power * 10.0f * sindf(throwAngle);
                bomb->speed.y = bobOmbBarrage_CurPlayer->power * 1.5f * 10.0f;
                Hu3DModelAttrChange(bomb->shadowModel, HU3D_ATTR_DISPOFF, 0);
                Hu3DMotionTimeSet(model, 0.0f);
            } else if (power > 0.1f) {
                bobOmbBarrage_CurPlayer->work.state = BARRAGE_PLAYER_AIM;
                bobOmbBarrage_CurPlayer->power = ((power - 0.1f) * 1.1111112f * 0.9f + 0.1f) * 5.0f;
                offset.x = bobOmbBarrage_Players[0].pos.x - bobOmbBarrage_CurPlayer->pos.x;
                offset.z = bobOmbBarrage_Players[0].pos.z - bobOmbBarrage_CurPlayer->pos.z;
                aim = atan2df(offset.x, offset.z);
                if (aim < 0.0f) {
                    aim += 360.0f;
                }
                aim += 90.0f;
                if (aim > 360.0f) {
                    aim -= 360.0f;
                }
                if ((aim >= 180.0f) & (aim < 360.0f)) {
                    bobOmbBarrage_CurPlayer->nextAngle = bobOmbBarrage_CurPlayer->angle = aim;
                    angle = bobOmbBarrage_CurPlayer->angle = aim;
                } else {
                    angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle;
                }
                frame = (length - start) * power + start;
                Hu3DMotionTimeSet(model, frame);
            }
            break;
        case BARRAGE_PLAYER_THROW:
            angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle;
            motion = bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].motions[11];
            if (bobOmbBarrage_MotionDoneCheck(model, motion) != 0) {
                bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state = BARRAGE_PLAYER_IDLE;
                Hu3DMotionShiftSet(model, Hu3DModelMotionGet(bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].motions[0]), 0, 8, 2);
            }
            break;
        case BARRAGE_PLAYER_BURNED:
            if (bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.hitTime > 40) {
                bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state = BARRAGE_PLAYER_IDLE;
                Hu3DMotionCopy(model, bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].motions[0]);
                bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.hitTime = 0;
            } else {
                bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.hitTime++;
            }
            break;
        case BARRAGE_PLAYER_STAND:
            angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle;
            break;
        case BARRAGE_PLAYER_WIN_START:
            angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle;
            bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state = BARRAGE_PLAYER_WIN;
            model = bobOmbBarrage_Objects.models->model[bobOmbBarrage_CurPlayerNo + 4];
            Hu3DMotionShiftSet(model, Hu3DModelMotionGet(bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].motions[7]), 0, 8, 0);
            break;
        case BARRAGE_PLAYER_WIN:
            angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle;
            if (bobOmbBarrage_MotionDoneCheck(model, bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].motions[7]) != 0) {
                bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state = BARRAGE_PLAYER_WIN_DONE;
            }
            break;
        case BARRAGE_PLAYER_STOP:
            angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle = 270.0f;
            bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state = BARRAGE_PLAYER_STOPPED;
            break;
        case BARRAGE_PLAYER_WIN_DONE:
        default:
            angle = bobOmbBarrage_CurPlayer->angle = bobOmbBarrage_CurPlayer->nextAngle = 270.0f;
            break;
    }
    model = bobOmbBarrage_Objects.models->model[bobOmbBarrage_CurPlayerNo + 4];
    angle -= 90.0f;
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    Hu3DModelPosSet(model, bobOmbBarrage_CurPlayer->pos.x, bobOmbBarrage_CurPlayer->pos.y, bobOmbBarrage_CurPlayer->pos.z);
    Hu3DModelRotSet(model, 0.0f, angle, 0.0f);
    Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
    for (i = 0; i < 2; i++) {
        bobOmbBarrage_BombMain(i);
    }
}

// A bomb: rolls up, is held, flies and explodes.
void bobOmbBarrage_BombMain(s32 index) {
    Vec step;
    Vec start;
    Vec offset;
    BarrageBomb *bomb;
    BarrageStart *place;
    s32 state;
    s32 fuse;
    s32 hit;
    s32 done;
    s32 frames;
    s16 player;
    f32 rate;
    f32 length;
    f32 y;
    f32 height;
    f32 size;

    bomb = &bobOmbBarrage_CurPlayer->work.u.bombs[index];
    state = bomb->state;
    fuse = bomb->fuse;
    switch (state) {
        case BARRAGE_BOMB_OFF:
            bomb->time = 0;
            break;
        case BARRAGE_BOMB_WAIT:
            if (bobOmbBarrage_CurPlayer->work.newBomb != 0) {
                state = BARRAGE_BOMB_ROLL;
                bomb->time = 0;
                bobOmbBarrage_CurPlayer->work.newBomb = 0;
                Hu3DModelAttrChange(bomb->model, HU3D_ATTR_DISPOFF, 0);
                Hu3DModelAttrChange(bomb->shadowModel, HU3D_ATTR_DISPOFF, 0);
                HuVecCopyXYZ(&bomb->pos, bobOmbBarrage_CurPlayer->pos.x + 100.0f, bobOmbBarrage_CurPlayer->pos.y, bobOmbBarrage_CurPlayer->pos.z + 140.0f);
            }
            break;
        case BARRAGE_BOMB_ROLL:
            rate = bomb->time / 20.0f;
            place = &bobOmbBarrage_StartPlaces[bobOmbBarrage_CurPlayerNo];
            step.x = start.x = place->pos.x + 100.0f;
            step.y = start.y = place->pos.y;
            start.z = place->pos.z;
            step.z = start.z + 140.0f;
            bomb->pos.x = (start.x - step.x) * rate + step.x;
            // Bug in the game: this was probably meant for pos.y. The next line replaces it.
            bomb->pos.z = step.y;
            bomb->pos.z = (start.z - step.z) * rate + step.z;
            bomb->time++;
            if (bomb->time >= 14.0f) {
                state = BARRAGE_BOMB_LIE;
                bomb->time = 0;
            }
            break;
        case BARRAGE_BOMB_LIE:
            Hu3DModelAttrChange(bomb->model, HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(bomb->shadowModel, HU3D_ATTR_DISPOFF, 0);
            break;
        case BARRAGE_BOMB_PICKED_UP:
            state = BARRAGE_BOMB_HELD;
            fuse = 0;
            break;
        case BARRAGE_BOMB_HELD:
            Hu3DModelAttrChange(bomb->shadowModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            break;
        case BARRAGE_BOMB_FLY:
            length = HuVecGetLength3F(&bomb->speed);
            if (length > 40.0f && bomb->speed.y < 0.0f) {
                length = 1.0f / length * 40.0f;
                step.x = length * bomb->speed.x;
                step.y = length * bomb->speed.y;
                step.z = length * bomb->speed.z;
            } else {
                step.x = bomb->speed.x;
                step.y = bomb->speed.y;
                step.z = bomb->speed.z;
            }
            bomb->pos.x += step.x;
            bomb->pos.y += step.y;
            bomb->pos.z += step.z;
            bomb->speed.y -= 4.0f;
            hit = bobOmbBarrage_BombHitCheck(bomb);
            if (hit == 4) {
                HuAudSeqFadeOut(75);
                HuAudFXPlay(0x1B3);
                bobOmbBarrage_GameState = BARRAGE_GAME_STOP;
                bobOmbBarrage_Players[0].work.heldBomb = 0;
                bobOmbBarrage_Players[0].work.state = BARRAGE_PLAYER_IDLE;
                bomb->pos.y = 4.0f;
                state = BARRAGE_BOMB_HIT;
                bobOmbBarrage_HeldBombsHide();
            } else if (bobOmbBarrage_BombBounce(bomb) == 0 && hit != -1) {
                state = BARRAGE_BOMB_BLAST;
                fuse = 0;
                Hu3DModelAttrChange(bomb->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(bomb->heldModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(bomb->shadowModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(bomb->blastModel, HU3D_ATTR_DISPOFF, 0);
                Hu3DModelPosSet(bomb->blastModel, bomb->pos.x, bomb->pos.y, bomb->pos.z);
                Hu3DModelRotSet(bomb->blastModel, 0.0f, 0.0f, 0.0f);
                Hu3DModelScaleSet(bomb->blastModel, 1.0f, 1.0f, 1.0f);
                Hu3DMotionSpeedSet(bomb->blastModel, 1.0f);
                Hu3DMotionTimeSet(bomb->blastModel, 0.0f);
                if (hit == 2) {
                    Hu3DModelAttrChange(bomb->smokeModel, HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelPosSet(bomb->smokeModel, bomb->pos.x, 0.0f, bomb->pos.z);
                    Hu3DMotionSpeedSet(bomb->smokeModel, 1.0f);
                    Hu3DMotionTimeSet(bomb->smokeModel, 0.0f);
                    Hu3DModelPosSet(bomb->blastModel, bomb->pos.x, -10000.0f, bomb->pos.z);
                }
            }
            y = bomb->pos.y;
            if (y < -200.0f) {
                state = BARRAGE_BOMB_BLAST;
            } else if (y > 4000.0f) {
                state = BARRAGE_BOMB_BLAST;
            }
            break;
        case BARRAGE_BOMB_BLAST:
            HuVecCopyXYZ(&bomb->pos, bobOmbBarrage_CurPlayer->pos.x + 200.0f, bobOmbBarrage_CurPlayer->pos.y, bobOmbBarrage_CurPlayer->pos.z);
            state = BARRAGE_BOMB_BLASTING;
            break;
        case BARRAGE_BOMB_BLASTING:
            if (Hu3DMotionTimeGet(bomb->smokeModel) >= Hu3DModelMotionMaxTimeGet(bomb->smokeModel)) {
                Hu3DModelAttrChange(bomb->smokeModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
            frames = Hu3DModelMotionMaxTimeGet(bomb->blastModel);
            if ((s32) Hu3DMotionTimeGet(bomb->blastModel) >= frames) {
                Hu3DModelAttrChange(bomb->blastModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                done = 1;
            } else {
                done = 0;
            }
            if (done != 0) {
                state = BARRAGE_BOMB_GONE;
            }
            break;
        case BARRAGE_BOMB_GONE:
            if (bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.newBomb != 0) {
                if (bobOmbBarrage_GameState == BARRAGE_GAME_PLAY) {
                    HuAudFXPlay(0x1AF);
                }
                bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.newBomb = 0;
                state = BARRAGE_BOMB_ROLL;
                Hu3DModelAttrChange(bomb->model, HU3D_ATTR_DISPOFF, 0);
                Hu3DModelAttrChange(bomb->heldModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrChange(bomb->shadowModel, HU3D_ATTR_DISPOFF, 0);
                HuVecCopy3F(&bomb->pos, &bobOmbBarrage_StartPlaces[bobOmbBarrage_CurPlayerNo].pos);
                bomb->pos.x += 100.0f;
                bomb->pos.z += 200.0f;
                bomb->time = 0;
                fuse = 0;
            }
            break;
    }
    switch (bomb->state) {
        case BARRAGE_BOMB_OFF:
        case BARRAGE_BOMB_WAIT:
        case BARRAGE_BOMB_ROLL:
        case BARRAGE_BOMB_LIE:
        case BARRAGE_BOMB_BLAST:
            break;
        case BARRAGE_BOMB_PICKED_UP:
            fuse++;
            break;
        case BARRAGE_BOMB_HELD:
            fuse++;
            break;
        case BARRAGE_BOMB_FLY:
            fuse++;
            break;
    }
    if (fuse > 240) {
        fuse = 0;
        state = BARRAGE_BOMB_BLAST;
        HuAudFXPlay(0x1AE);
        if (bomb->state != BARRAGE_BOMB_FLY) {
            player = bobOmbBarrage_PlayerNoGet(bobOmbBarrage_CurPlayerNo);
            CharFXPlayPlayer(0x111, player);
            bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.state = BARRAGE_PLAYER_BURNED;
            bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.hitTime = 0;
            Hu3DModelAttrChange(bomb->heldModel, HU3D_ATTR_HOOK, 0);
            bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].work.heldBomb = -1;
            omVibrate(player, 20, 0, 20);
            Hu3DMotionCopy(bobOmbBarrage_Objects.models->model[bobOmbBarrage_CurPlayerNo + 4], bobOmbBarrage_Players[bobOmbBarrage_CurPlayerNo].motions[4]);
            HuVecCopy3F(&step, &bobOmbBarrage_CurPlayer->pos);
            step.y += 50.0f;
            HuVecCopyXYZ(&bomb->pos, step.x, step.y, step.z);
        }
        Hu3DModelAttrChange(bomb->heldModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(bomb->shadowModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrChange(bomb->blastModel, HU3D_ATTR_DISPOFF, 0);
        Hu3DModelPosSet(bomb->blastModel, bomb->pos.x, bomb->pos.y, bomb->pos.z);
        Hu3DModelRotSet(bomb->blastModel, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(bomb->blastModel, 1.0f, 1.0f, 1.0f);
        Hu3DMotionSpeedSet(bomb->blastModel, 1.0f);
        Hu3DMotionTimeSet(bomb->blastModel, 0.0f);
        HmfAnimBankSet(bomb->fuseAnim, 0);
    }
    if (fuse & 8) {
        HmfAnimBankSet(bomb->fuseAnim, 0);
    } else if (fuse > 200) {
        HmfAnimBankSet(bomb->fuseAnim, 4);
    } else if (fuse > 160) {
        HmfAnimBankSet(bomb->fuseAnim, 3);
    } else if (fuse > 120) {
        HmfAnimBankSet(bomb->fuseAnim, 2);
    } else if (fuse > 80) {
        HmfAnimBankSet(bomb->fuseAnim, 1);
    } else {
        HmfAnimBankSet(bomb->fuseAnim, 0);
    }
    bomb->state = state;
    bomb->fuse = fuse;
    Hu3DModelPosSet(bomb->model, bomb->pos.x, bomb->pos.y, bomb->pos.z);
    Hu3DModelPosSet(bomb->heldModel, bomb->pos.x, bomb->pos.y, bomb->pos.z);
    offset.x = (bomb->pos.x - 0.0f) * 0.68;
    offset.z = bomb->pos.z - -120.0f;
    if (offset.x * offset.x + offset.z * offset.z < 476100.0f) {
        height = 0.0f;
    } else {
        height = 200.0f;
    }
    size = 1.0f - (bomb->pos.y - height) * 0.001f;
    if (size > 1.0f) {
        size = 1.0f;
    }
    Hu3DModelScaleSet(bomb->shadowModel, size, 1.0f, size);
    Hu3DModelPosSet(bomb->shadowModel, bomb->pos.x, height, bomb->pos.z);
}

// What a bomb touches: 4 the lone player, 2 the water below, 0 the ground, -1 nothing.
s32 bobOmbBarrage_BombHitCheck(BarrageBomb *bomb) {
    Vec offset;
    s32 player = 0;
    f32 dist;
    f32 radius;

    if (bomb->pos.y < 100.0f && bomb->pos.y > -50.0f) {
        offset.x = bomb->pos.x - bobOmbBarrage_Players[player].pos.x;
        offset.z = bomb->pos.z - bobOmbBarrage_Players[player].pos.z;
        dist = offset.x * offset.x + offset.z * offset.z;
        if (dist < 16900.0f) {
            return 4;
        }
    }
    radius = 630.0f;
    if (bomb->pos.y < 0.0f) {
        offset.x = (bomb->pos.x - 0.0f) * 0.68;
        offset.z = bomb->pos.z - -120.0f;
        dist = offset.x * offset.x + offset.z * offset.z;
        if (dist < 396900.0f) {
            bomb->pos.y = 0.0f;
            HuAudFXPlayPlayerChecked(0x1B0, bobOmbBarrage_CurPlayerNo);
            return 2;
        }
    }
    if (bomb->pos.y < 100.0f) {
        offset.x = (bomb->pos.x - 0.0f) * 0.68;
        offset.z = bomb->pos.z - -120.0f;
        dist = offset.x * offset.x + offset.z * offset.z;
        if (dist > radius * radius) {
            HuAudFXPlayPlayerChecked(0x1AD, bobOmbBarrage_CurPlayerNo);
            return 0;
        }
    }
    return -1;
}

// Lets a falling bomb bounce off the lone player.
s32 bobOmbBarrage_BombBounce(BarrageBomb *bomb) {
    Vec offset;
    s32 player = 0;

    if (bomb->pos.y < 100.0f && bomb->pos.y > -5.0f) {
        offset.x = bomb->pos.x - bobOmbBarrage_Players[player].pos.x;
        offset.z = bomb->pos.z - bobOmbBarrage_Players[player].pos.z;
        if (offset.x * offset.x + offset.z * offset.z < 22500.0f) {
            if (bomb->speed.y < 0.0f) {
                bomb->speed.y *= -0.5f;
                bomb->speed.x *= 0.8f;
                bomb->speed.z *= 0.8f;
                HuAudFXPlay(0x1B2);
            }
        }
    }
    return 0;
}

// Whether a model has finished a motion.
s32 bobOmbBarrage_MotionDoneCheck(s16 model, s16 motion) {
    s32 length = Hu3DModelMotionMaxTimeGet(motion);

    if (Hu3DMotionShiftTimeGet(model) == -1.0f && (s32) Hu3DMotionTimeGet(model) >= length) {
        return TRUE;
    }
    return FALSE;
}

// Random number from 0 to below 1.
f32 bobOmbBarrage_Random(void) {
    return (rand8() & 0xFF) * 0.00390625f;
}

// Starts the motions for a win of the lone player.
void bobOmbBarrage_LoneWin(void) {
    s32 i;
    s16 player;
    s16 model;

    for (i = 1; i < 4; i++) {
        bobOmbBarrage_Players[i].work.state = BARRAGE_PLAYER_STOP;
        Hu3DMotionCopy(bobOmbBarrage_Objects.models->model[i + 4], bobOmbBarrage_Players[i].motions[8]);
    }
    model = bobOmbBarrage_Objects.models->model[4];
    bobOmbBarrage_Players[0].work.state = BARRAGE_PLAYER_WIN;
    Hu3DMotionCopy(model, bobOmbBarrage_Players[0].motions[7]);
    player = bobOmbBarrage_PlayerNoGet(0);
    CharVoicePlay(bobOmbBarrage_PlayerFiles[gPlayers[player].character][9]);
}

// Starts the motions for a win of the team.
void bobOmbBarrage_TeamWin(void) {
    s32 i;
    s16 player;

    for (i = 1; i < 4; i++) {
        bobOmbBarrage_Players[i].work.state = BARRAGE_PLAYER_WIN_START;
        player = bobOmbBarrage_PlayerNoGet(i);
        CharVoicePlay(bobOmbBarrage_PlayerFiles[gPlayers[player].character][9]);
    }
}

// Hides all bombs and stops the team.
void bobOmbBarrage_BombsHide(void) {
    BarrageBomb *bomb;
    s32 held;
    s32 i;
    s32 j;
    s16 model;

    for (i = 1; i < 4; i++) {
        held = bobOmbBarrage_Players[i].work.heldBomb;
        bomb = &bobOmbBarrage_Players[i].work.u.bombs[held];
        if (held != -1) {
            Hu3DModelAttrChange(bomb->model, HU3D_ATTR_HOOK, 0);
        }
        for (j = 0; j < 2; j++) {
            bomb = &bobOmbBarrage_Players[i].work.u.bombs[j];
            bomb->state = BARRAGE_BOMB_OFF;
            Hu3DModelAttrChange(bomb->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(bomb->heldModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(bomb->shadowModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(bomb->blastModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(bomb->smokeModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        bobOmbBarrage_Players[i].work.state = BARRAGE_PLAYER_STOP;
        model = bobOmbBarrage_Objects.models->model[i + 4];
        Hu3DMotionShiftSet(model, Hu3DModelMotionGet(bobOmbBarrage_Players[i].motions[0]), 0, 20, 0);
    }
}

// Hides the bombs that are held and stops the team.
void bobOmbBarrage_HeldBombsHide(void) {
    BarrageBomb *bomb;
    s32 held;
    s32 i;
    s16 model;

    for (i = 1; i < 4; i++) {
        held = bobOmbBarrage_Players[i].work.heldBomb;
        bomb = &bobOmbBarrage_Players[i].work.u.bombs[held];
        if (held != -1) {
            Hu3DModelAttrChange(bomb->model, HU3D_ATTR_HOOK, 0);
            Hu3DModelAttrChange(bomb->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(bomb->heldModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(bomb->shadowModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(bomb->blastModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(bomb->smokeModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        bobOmbBarrage_Players[i].work.state = BARRAGE_PLAYER_STOP;
        model = bobOmbBarrage_Objects.models->model[i + 4];
        Hu3DMotionShiftSet(model, Hu3DModelMotionGet(bobOmbBarrage_Players[i].motions[0]), 0, 20, 0);
    }
}

// Hides all bombs when the time is up.
void bobOmbBarrage_GameStop(void) {
    bobOmbBarrage_BombsHide();
}

// Stops the turn or jump of the lone player.
void bobOmbBarrage_MotionClear(void) {
    bobOmbBarrage_LoneMotion.mode = -1;
}

// Starts a turn of the lone player.
void bobOmbBarrage_TurnStart(f32 from, f32 to, s32 length) {
    bobOmbBarrage_LoneMotion.mode = 0;
    bobOmbBarrage_LoneMotion.time = 0;
    bobOmbBarrage_LoneMotion.length = length;
    bobOmbBarrage_LoneMotion.angleFrom = from;
    bobOmbBarrage_LoneMotion.angleTo = to;
}

// Turns the lone player.
void bobOmbBarrage_TurnUpdate(void) {
    f32 rate;
    f32 angle;

    rate = (f32) bobOmbBarrage_LoneMotion.time / bobOmbBarrage_LoneMotion.length;
    rate = -(rate - 1.0f) * (rate - 1.0f) + 1.0f;
    if (rate < 0.0f) {
        rate = 0.0f;
    }
    if (rate > 1.0f) {
        rate = 1.0f;
    }
    angle = (bobOmbBarrage_LoneMotion.angleTo - bobOmbBarrage_LoneMotion.angleFrom) * rate + bobOmbBarrage_LoneMotion.angleFrom;
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    bobOmbBarrage_Players[0].rotY = bobOmbBarrage_Players[0].nextAngle = angle;
}

// Starts the jump of the lone player after a hit.
void bobOmbBarrage_JumpStart(f32 height, s32 length) {
    bobOmbBarrage_LoneMotion.mode = 1;
    bobOmbBarrage_LoneMotion.time = 0;
    bobOmbBarrage_LoneMotion.length = length;
    bobOmbBarrage_LoneMotion.height = 0.0f;
    bobOmbBarrage_LoneMotion.maxHeight = height;
}

// Height of the lone player in the jump.
void bobOmbBarrage_JumpUpdate(void) {
    f32 rate;
    f32 height;

    rate = (f32) bobOmbBarrage_LoneMotion.time / bobOmbBarrage_LoneMotion.length;
    rate = -(2.0f * rate - 1.0f) * (2.0f * rate - 1.0f) + 1.0f;
    if (rate < 0.0f) {
        rate = 0.0f;
    }
    if (rate > 1.0f) {
        rate = 1.0f;
    }
    height = rate * bobOmbBarrage_LoneMotion.maxHeight;
    if (height < 0.0f) {
        height = 0.0f;
    }
    bobOmbBarrage_LoneMotion.height = height;
}

// Player number of the lone player.
s32 bobOmbBarrage_LonePlayerFind(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gPlayers[i].group == 0) {
            return i;
        }
    }
    return 0;
}

// Puts the lone player first and the others in a random order.
void bobOmbBarrage_PlayerOrderSet(void) {
    s32 number;
    s32 count;
    s32 i;

    for (i = 0; i < 4; i++) {
        bobOmbBarrage_PlayerOrder[i] = -1;
    }
    bobOmbBarrage_PlayerOrder[0] = bobOmbBarrage_LonePlayerFind();
    number = bobOmbBarrage_Random() * 2.9999f;
    for (i = 0, count = 0; i < 4; i++) {
        if (bobOmbBarrage_PlayerOrder[0] != i) {
            if (number == count) {
                break;
            }
            count++;
        }
    }
    bobOmbBarrage_PlayerOrder[1] = i;
    number = bobOmbBarrage_Random() * 1.9999f;
    for (i = 0, count = 0; i < 4; i++) {
        if (bobOmbBarrage_PlayerOrder[0] != i && bobOmbBarrage_PlayerOrder[1] != i) {
            if (number == count) {
                break;
            }
            count++;
        }
    }
    bobOmbBarrage_PlayerOrder[2] = i;
    for (i = 0; i < 4; i++) {
        if (bobOmbBarrage_PlayerOrder[0] != i && bobOmbBarrage_PlayerOrder[1] != i && bobOmbBarrage_PlayerOrder[2] != i) {
            break;
        }
    }
    bobOmbBarrage_PlayerOrder[3] = i;
}

// Player number for a place in the order.
s32 bobOmbBarrage_PlayerNoGet(s32 index) {
    return bobOmbBarrage_PlayerOrder[index];
}
