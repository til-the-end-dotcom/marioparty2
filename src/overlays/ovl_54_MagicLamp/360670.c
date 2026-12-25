/*
 * The Magic Lamp: the Mushroom Genie comes and flies away with the player, to Toad and the star. The board goes on
 * afterwards.
 */
#include "common.h"
#include "rom.h"
#include "game/board.h"
#include "game/mgobj.h"
#include "libfuncs.h"

#define OBJ_MODEL_MTX(obj) ((f32 (*)[4])HmfModelData[(obj)->omObj1->model[0]].mtx)

extern Object *magicLamp_GenieObj; // the Mushroom Genie
extern s16 magicLamp_WhiteGroup; // white area over the background, fades out
extern s16 magicLamp_WhiteAnim; // its picture
extern s32 magicLamp_PlayerNo; // number of the player
extern GW_PLAYER *magicLamp_Player; // the player
extern s16 magicLamp_GeniePulseMode; // 1 pulse, 0 normal size, -1 leave the size alone
extern s16 magicLamp_PlayerHoldF; // the player rides on the Genie
extern s16 magicLamp_PlayerFollowF; // the player turns with the Genie
extern s16 magicLamp_GenieFloatF; // the Genie floats up and down
extern f32 magicLamp_PlayerDist; // distance between player and Genie

void magicLamp_Exit(omObjData *);
void magicLamp_ModelKill(void);
void magicLamp_CameraKill(void);
void magicLamp_Main(void);
void magicLamp_ModelInit(void);
void magicLamp_CameraInit(void);
void magicLamp_QuitCheck(omObjData *obj);

// Overlay entry: the Magic Lamp was used.
void magicLamp_OvlEntry(void) {
    magicLamp_PlayerNo = GwSystem.current_player_index;
    omInitObjMan(80, 80);
    magicLamp_CameraInit();
    magicLamp_ModelInit();
    HuWinInit();
    omAddPrcObj(magicLamp_Main, 0x300, 0x4000, 0);
    omAddObj(0x1000, 0, 0, -1, magicLamp_QuitCheck);
    mbSubMusId = HuAudSubSeqPlay(0x5E);
    HuAudFXPlay(0x367);
    WipeColorSet(255, 255, 255);
    InitFadeIn(0, 16);
}

// Lets the Genie float, grow and shrink, and keeps the player on it.
void magicLamp_GenieMain(omObjData *obj) {
    f32 x;
    f32 y;

    if (magicLamp_GeniePulseMode == 1) {
        x = 1.0f - sindf(obj->scale.x) / 5.0f;
        y = 1.0f - sindf(obj->scale.x) / 5.0f;
        HuVecCopyXYZ(&magicLamp_GenieObj->scale, x, y, 1.0f - sindf(obj->scale.x) / 5.0f);
        obj->scale.x += 40.0f;
    } else if (magicLamp_GeniePulseMode == 0) {
        HuVecCopyXYZ(&magicLamp_GenieObj->scale, 1.0f, 1.0f, 1.0f);
    }
    if (magicLamp_GenieFloatF != 0) {
        magicLamp_GenieObj->velocity.x = sindf(obj->rot.y) * 30.0f;
        obj->rot.y += 2.0f;
        if (obj->rot.y >= 360.0f) {
            obj->rot.y -= 360.0f;
        }
    }
    if (magicLamp_PlayerHoldF != 0) {
        magicLamp_Player->player_obj->velocity.x = magicLamp_PlayerDist * magicLamp_GenieObj->scale.x + magicLamp_GenieObj->velocity.x;
        HuVecCopy3F(&magicLamp_Player->player_obj->coords, &magicLamp_GenieObj->coords);
        HuVecCopy3F(&magicLamp_Player->player_obj->scale, &magicLamp_GenieObj->scale);
    }
    if (magicLamp_PlayerFollowF != 0) {
        magicLamp_Player->player_obj->rot.x = magicLamp_GenieObj->rot.x;
        magicLamp_Player->player_obj->rot.z = magicLamp_GenieObj->rot.z;
    }
}

// The Genie comes, takes the player along and flies away with them.
void magicLamp_Main(void) {
    f32 speed;
    f32 angle;
    f32 scale;
    s32 i;

    HuPrcSleep(16);
    HuPrcSleep(30);
    MBPlayerMotionShiftSet(magicLamp_PlayerNo, -1, 0, 10, 2);
    HuPrcSleep(15);
    magicLamp_GeniePulseMode = 0;
    MBDlgResultWinExec(0x1E9);
    magicLamp_GenieFloatF = 0;
    speed = 20.0f;
    while (magicLamp_GenieObj->velocity.x < 1000.0f) {
        magicLamp_GenieObj->velocity.x = speed + magicLamp_GenieObj->velocity.x;
        speed += 5.0f;
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&magicLamp_GenieObj->coords, -1600.0f, -100.0f, 1600.0f);
    magicLamp_GenieFloatF = 1;
    HuMtxRotXF(OBJ_MODEL_MTX(magicLamp_GenieObj), 0.0f);
    magicLamp_GenieObj->rot.x = sindf(45.0f);
    magicLamp_GenieObj->rot.z = cosdf(45.0f);
    speed = 50.0f;
    while (magicLamp_GenieObj->coords.x < 0.0f) {
        magicLamp_GenieObj->coords.x += speed * 2.0f;
        magicLamp_GenieObj->coords.z += speed * 2.0f;
        speed -= 1.6f;
        if (speed <= 5.0f) {
            speed = 5.0f;
        }
        HuPrcVSleep();
    }
    MBPlayerMotionSet(magicLamp_PlayerNo, 2, 0);
    {
        Vec pos = { 0.0f, -30.0f, 3200.0f };
        Vec arc = { 0.0f, 0.0f, 0.0f };

        MBTweenArcCreate(magicLamp_PlayerNo, &pos, 20, &arc);
    }
    magicLamp_Player->player_obj->velocity.y = 30.0f;
    magicLamp_Player->player_obj->velocity.z = -2.5f;
    HuPrcSleep(20);
    magicLamp_Player->player_obj->velocity.y = magicLamp_Player->player_obj->velocity.z = angle = 0.0f;
    magicLamp_PlayerDist = magicLamp_Player->player_obj->coords.y - magicLamp_GenieObj->coords.y - 10.0f;
    magicLamp_PlayerHoldF = 1;
    magicLamp_PlayerFollowF = 1;
    MBPlayerMotionSet(magicLamp_PlayerNo, -1, 2);
    {
        Vec pos = { 500.0f, 0.0f, 4000.0f };

        MBTweenTurnCreate(magicLamp_PlayerNo, &pos, 5, NULL);
    }
    HuPrcSleep(5);
    MBDlgWinExecY(-1, 0x1EA, 40);
    {
        Vec pos = { 200.0f, 200.0f, 5000.0f };
        Vec arc = { 0.0f, 0.0f, -200.0f };

        MBTweenTurnCreate(0, &pos, 30, magicLamp_GenieObj);
        MBTweenArcCreate((s32)magicLamp_GenieObj, &pos, 30, &arc);
    }
    for (i = 0; i < 30; i++) {
        HuMtxRotXF(OBJ_MODEL_MTX(magicLamp_GenieObj), angle);
        HuMtxRotXF(OBJ_MODEL_MTX(magicLamp_Player->player_obj), angle);
        angle -= 2.0f;
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    magicLamp_GeniePulseMode = -1;
    for (i = 256; i >= 0; i -= 8) {
        HuSprAlphaSet(magicLamp_WhiteGroup, 0, i);
        HuPrcVSleep();
    }
    HuSprAlphaSet(magicLamp_WhiteGroup, 0, 0);
    HuAudFXPlay(0x361);
    {
        Vec look = { 300.0f, -100.0f, 3201.0f };
        Vec start = { -200.0f, 0.0f, 3200.0f };
        Vec pos = { 0.0f, -100.0f, 3200.0f };
        Vec arc = { -300.0f, 0.0f, 0.0f };

        HuVecCopy3F(&magicLamp_GenieObj->coords, &start);
        HuVecCopyXYZ(&magicLamp_GenieObj->scale, 0.1f, 0.1f, 0.1f);
        HuMtxRotXF(OBJ_MODEL_MTX(magicLamp_GenieObj), 0.0f);
        HuMtxRotXF(OBJ_MODEL_MTX(magicLamp_Player->player_obj), 0.0f);
        magicLamp_GenieObj->rot.x = sindf(-90.0f);
        magicLamp_GenieObj->rot.z = cosdf(-90.0f);
        MBTweenTurnCreate(0, &look, 60, magicLamp_GenieObj);
        MBTweenArcCreate((s32)magicLamp_GenieObj, &pos, 60, &arc);
    }
    scale = 0.05f;
    for (i = 0; i < 60; i++) {
        HuVecCopyXYZ(&magicLamp_GenieObj->scale, scale, scale, scale);
        scale += 0.017;
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&magicLamp_GenieObj->scale, 1.0f, 1.0f, 1.0f);
    magicLamp_PlayerFollowF = 0;
    {
        Vec dir;

        MBVecForwardSet(&dir);
        MBVecTurnCreate(&magicLamp_Player->player_obj->rot, &dir, &magicLamp_Player->player_obj->rot, 10);
        HuPrcSleep(10);
        MBPlayerMotionSet(magicLamp_PlayerNo, 5, 0);
        CharFXPlay(0x103, gPlayers[magicLamp_PlayerNo].character);
        HuPrcSleep(50);
        MBPlayerMotionSet(magicLamp_PlayerNo, -1, 2);
        dir.x = 1.0f;
        dir.z = 0.0f;
        MBVecTurnCreate(&magicLamp_Player->player_obj->rot, &dir, &magicLamp_Player->player_obj->rot, 10);
    }
    HuPrcSleep(10);
    magicLamp_PlayerFollowF = 1;
    HuAudFXPlay(0x362);
    {
        Vec look = { 0.0f, -100.0f, 3199.0f };
        Vec pos = { 200.0f, 0.0f, 3200.0f };
        Vec arc = { 300.0f, 0.0f, 0.0f };

        MBTweenTurnCreate(0, &look, 60, magicLamp_GenieObj);
        MBTweenArcCreate((s32)magicLamp_GenieObj, &pos, 60, &arc);
    }
    scale = 1.0f;
    for (i = 0; i < 60; i++) {
        HuVecCopyXYZ(&magicLamp_GenieObj->scale, scale, scale, scale);
        scale -= 0.017;
        if (scale < 0.1f) {
            break;
        }
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&magicLamp_GenieObj->scale, 0.0f, 0.0f, 0.0f);
    omSysExitReq = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Leaves the overlay.
void magicLamp_Exit(omObjData *obj) {
    if (WipeStatGet() == 0) {
        magicLamp_CameraKill();
        magicLamp_ModelKill();
        HuWinAllKill();
        omOvlReturnEx(1);
    }
}

// Fades out when the overlay has to end.
void magicLamp_QuitCheck(omObjData *obj) {
    if (omSysExitReq != 0) {
        WipeColorSet(255, 255, 255);
        InitFadeOut(0, 20);
        obj->func = magicLamp_Exit;
    }
}

// Loads the player, the Genie and the white area.
void magicLamp_ModelInit(void) {
    void *data;
    omObjData *obj;

    MBModelInit();
    MBPlayerModelInit();
    magicLamp_WhiteGroup = SprCreate(1, 5);
    data = DataRead(0xA0189);
    magicLamp_WhiteAnim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(magicLamp_WhiteGroup, 0, magicLamp_WhiteAnim, 0);
    SprPrioSet(magicLamp_WhiteGroup, 0, 10);
    HuSprAnmModeSet(magicLamp_WhiteGroup, 0, HUSPR_ANM_FRAMES);
    SprAttrSet(magicLamp_WhiteGroup, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_BACK);
    SprPosSet(magicLamp_WhiteGroup, 0, 160, 120);
    SprScaleSet(magicLamp_WhiteGroup, 0, 20.0f, 20.0f);
    MBPlayerModelDefaultCreate(magicLamp_PlayerNo);
    MBPlayerMotionSet(magicLamp_PlayerNo, 4, 2);
    magicLamp_Player = BoardPlayerGet(magicLamp_PlayerNo);
    HuVecCopyXYZ(&magicLamp_Player->player_obj->coords, 150.0f, -100.0f, 3000.0f);
    magicLamp_Player->player_obj->flags |= 1;
    magicLamp_GenieObj = MBModelCreate(114, NULL);
    HuVecCopyXYZ(&magicLamp_GenieObj->coords, -150.0f, -50.0f, 3000.0f);
    HuMtxRotXF(OBJ_MODEL_MTX(magicLamp_GenieObj), -60.0f);
    obj = omAddObj(0x1000, 0, 0, -1, magicLamp_GenieMain);
    obj->rot.y = 0.0f;
    obj->scale.x = 0.0f;
}

// Removes them.
void magicLamp_ModelKill(void) {
    MBModelKill(magicLamp_GenieObj);
    MBPlayerModelKill(magicLamp_PlayerNo);
    SprAnimKill(magicLamp_WhiteAnim);
    SprKill(magicLamp_WhiteGroup);
}

// Sets up the camera and the background.
void magicLamp_CameraInit(void) {
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    MBBackDataInit(hvq_data_ROM_START);
    MBBackLoad(0);
    MBCameraNearFarSet(200.0f, 3000.0f);
}

// Removes the background.
void magicLamp_CameraKill(void) {
    MBBackKill();
    MBBackClose();
}
