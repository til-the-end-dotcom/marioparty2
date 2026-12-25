/*
 * Slot Car Derby: the stage, the effects and the displays.
 * Objects: starter, start lights with the record, balloons at the track, smoke and sparks. Flat animations in the 3D
 * picture, and the speed of each car.
 */
#include "common.h"
#include "overlays/ovl_30.h"
#include "game/matrix.h"
#include "game/save.h"
#include "libfuncs.h"

#define SIGN_NUM 16

#define EFFECT_NUM 32

#define BALLOON_NUM 5

#define DIGIT_NUM 7

#define ANIM_FREE ((Gfx *)-1)

#define ANIM_STOP 0x01   // the picture does not change

#define ANIM_HOLD 0x02   // the last picture stays at the end

#define ANIM_HIDE 0x04   // hide the animation at the end

#define ANIM_FILTER 0x18 // texture filter

#define ANIM_FILTER_NO(no) ((no) << 3)
#define ANIM_HIDDEN 0x20 // the animation is not shown

#define ANIM_KILL 0x40   // remove the animation at the end

#define ANIM_FLAT 0x80   // the animation does not turn to the camera

#define EFFECT_FIRE 0

#define EFFECT_SMOKE 1

#define EFFECT_SPARK 2 // Unused in the game: nothing adds this effect

/* number of bits of a texture coordinate */
#define TEX_MASK(n) ((n) <= 2 ? 1 : (n) <= 4 ? 2 : (n) <= 8 ? 3 : (n) <= 16 ? 4 : (n) <= 32 ? 5 : (n) <= 64 ? 6 : (n) <= 128 ? 7 : (n) <= 256 ? 8 : 9)

/* a matrix with its integer and fraction parts */
typedef union SlotCarMtx {
    Mtx m;
    struct {
        u16 i[4][4];
        u16 f[4][4];
    } part;
} SlotCarMtx;

/* a flat animation in the 3D picture */
typedef struct SlotCarAnim {
    /* 0x00 */ Gfx *texDl;
    /* 0x04 */ Gfx *drawDl[3];
    /* 0x10 */ Vtx *vtx[3];
    /* 0x1C */ HmfData *hmf;
    /* 0x20 */ s8 type;
    /* 0x22 */ u16 animNo;
    /* 0x24 */ s16 pattern;
    /* 0x26 */ s16 unk26; // only written
    /* 0x28 */ u8 flags;
    /* 0x29 */ u8 a;
    /* 0x2A */ u8 r;
    /* 0x2B */ u8 g;
    /* 0x2C */ u8 b;
    /* 0x30 */ f32 time;
    /* 0x34 */ f32 speed;
    /* 0x38 */ Vec pos;
    /* 0x44 */ Vec scale;
    /* 0x50 */ Vec rot;
} SlotCarAnim; //sizeof 0x5C

/* work data of the start lights and the lap record */
typedef struct SlotCarSign {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 flags;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ s16 time;
    /* 0x0C */ s32 unk0C; // only written
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec rot;
    /* 0x28 */ Vec scale;
    /* 0x34 */ char unk34[0xC];
    /* 0x40 */ s16 work[4][4];
} SlotCarSign; // sizeof 0x60

/* smoke and sparks of the cars */
typedef struct SlotCarEffect {
    /* 0x00 */ s8 animNo;
    /* 0x01 */ s8 type;
    /* 0x02 */ s16 pattern;
    /* 0x04 */ s16 time;
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec rot;
    /* 0x20 */ Vec scale;
    /* 0x2C */ Vec unk2C; // only written
} SlotCarEffect; // sizeof 0x38

/* a balloon next to the track */
typedef struct SlotCarBalloon3D {
    /* 0x00 */ s16 animNo;
    /* 0x02 */ s16 unk02; // -1: the balloon stands still
    /* 0x04 */ s16 angle;
    /* 0x06 */ s16 unk06; // only written
    /* 0x08 */ f32 scale;
    /* 0x0C */ Vec pos;
} SlotCarBalloon3D; // sizeof 0x18

/* position of the speed of a player on the screen */
typedef struct SlotCarScorePos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} SlotCarScorePos;

extern s32 slotCarDerby_StageState;
extern s32 slotCarDerby_IsRecordStopped;
extern s32 slotCarDerby_AnimBufferNo;
extern s32 slotCarDerby_StageNo;
extern s32 slotCarDerby_RaceTime;
extern s32 slotCarDerby_RecordTime;
extern s32 slotCarDerby_IsNewRecord;
extern s32 slotCarDerby_IsStageMade;
extern Vec slotCarDerby_StarterPos[]; // by course
extern Vec slotCarDerby_SignPos[]; // by course
extern s32 slotCarDerby_DigitXs[DIGIT_NUM];
extern s32 slotCarDerby_RecordDigits[DIGIT_NUM];
extern s32 slotCarDerby_RecordReadNos[]; // place in the save data, by course
extern Vec slotCarDerby_BalloonPos[BALLOON_NUM];
extern s32 slotCarDerby_RecordWriteNos[]; // place in the save data, by course
extern s32 slotCarDerby_RecordSaveStep;
extern s32 slotCarDerby_SignTimes[];
extern s32 slotCarDerby_TimeDigits[5];
extern s16 slotCarDerby_TexFilters[];
extern SlotCarScorePos slotCarDerby_SpeedPos[];
extern s16 slotCarDerby_IsSpeedLoaded;
extern s32 slotCarDerby_SignLampModels[2];
extern SlotCarSign *slotCarDerby_Signs;
extern SlotCarEffect *slotCarDerby_Effects;
extern s32 slotCarDerby_TimeSprite;
extern s32 slotCarDerby_RecordSprite;
extern SlotCarBalloon3D *slotCarDerby_TrackBalloons;
extern SlotCarAnim *slotCarDerby_FlatAnims;
extern s32 slotCarDerby_EffectAnims[3];
extern s32 slotCarDerby_EffectSprite;
extern s32 slotCarDerby_FlatAnimMax;
extern Gfx *slotCarDerby_FlatAnimDl[3];
extern Mtx *slotCarDerby_FlatAnimMtx[3];
extern s32 slotCarDerby_FlatAnimModel;
extern s16 slotCarDerby_SpeedFaceAnims[];
extern s16 slotCarDerby_SpeedAnims[3];
extern s16 slotCarDerby_SpeedSprites[];
void slotCarDerby_StarterInit(omObjData *obj);
void slotCarDerby_SignInit(omObjData *obj);
void slotCarDerby_EffectInit(omObjData *obj);
void slotCarDerby_TrackBalloonInit(omObjData *obj);
void slotCarDerby_StarterMain(omObjData *obj);
void slotCarDerby_SignMain(omObjData *obj);
void slotCarDerby_EffectMain(omObjData *obj);
void slotCarDerby_TrackBalloonMain(omObjData *obj);
void slotCarDerby_EffectStart(s32 type, Vec *pos, Vec *rot);
void slotCarDerby_WorkPtrSet(omObjData *obj, SlotCarSign *sign);
SlotCarSign *slotCarDerby_WorkPtrGet(omObjData *obj);
void slotCarDerby_ScreenPosGet(s32 camNo, Vec *pos, f32 *screen);
void slotCarDerby_FlatAnimInit(u8 num);
s16 slotCarDerby_FlatAnimCreate(s16 animNo, u8 flags);
void slotCarDerby_FlatAnimBankSet(s16 id, s16 value);
void slotCarDerby_FlatAnimSpeedSet(s16 id, f32 value);
void slotCarDerby_FlatAnimPosSet(s16 id, f32 x, f32 y, f32 z);
void slotCarDerby_FlatAnimScaleSet(s16 id, f32 x, f32 y, f32 z);
void slotCarDerby_FlatAnimRotSet(s16 id, f32 x, f32 y, f32 z);
void slotCarDerby_FlatAnimAttrSet(s16 id, s32 flags);
void slotCarDerby_FlatAnimAttrReset(s16 id, s32 flags);
void slotCarDerby_FlatAnimColorSet(s16 id, u8 r, u8 g, u8 b, s32 a);
void slotCarDerby_FlatAnimKill(s16 id);
void slotCarDerby_FlatAnimMain(void);
void slotCarDerby_FlatAnimDraw(void);
void slotCarDerby_FlatAnimClose(void);
void slotCarDerby_SpeedLoad(void);
s16 slotCarDerby_AnimLoad(s32 file);
f32 fabsf(f32);

/* change the state of the lights and the record */
void slotCarDerby_StageStateSet(s16 state) {
    s32 i;

    slotCarDerby_StageState = state;
    if (state == DERBY_GAME_GOAL) {
        for (i = 0; i < CAR_NUM; i++) {
            slotCarDerby_SpeedSet(i, -1.0f);
        }
    } else if (slotCarDerby_StageState == DERBY_GAME_EXIT) {
        slotCarDerby_FlatAnimClose();
        HuMemMemoryFreePerm(slotCarDerby_Signs);
        HuMemMemoryFreePerm(slotCarDerby_Effects);
        HuMemMemoryFreePerm(slotCarDerby_TrackBalloons);
    }
}

/* stop the time; returns 1 for a new record */
s32 slotCarDerby_RecordStop(s32 playerNo, s16 isGoal) {
    if (isGoal != 0 && slotCarDerby_IsRecordStopped == 0) {
        slotCarDerby_IsRecordStopped = 1;
    }
    if (slotCarDerby_RaceTime < slotCarDerby_RecordTime && slotCarDerby_IsWinnerIn != 0) {
        slotCarDerby_IsNewRecord = 1;
    }
    return slotCarDerby_IsNewRecord;
}

/* makes the starter, the lights, the balloons and the sparks */
void slotCarDerby_StageCreate(s16 course) {
    s32 i;
    SlotCarSign *sign;

    MgFloorObjs[MgFloorObjNum++] = omAddObj(10, 5, 8, -1, slotCarDerby_StarterInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(11, 4, 0, -1, slotCarDerby_SignInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(12, 0, 0, -1, slotCarDerby_TrackBalloonInit);
    MgFloorObjs[MgFloorObjNum++] = omAddObj(13, 0, 0, -1, slotCarDerby_EffectInit);
    slotCarDerby_Signs = HuMemMemoryAllocPerm(SIGN_NUM * sizeof(SlotCarSign));
    for (i = 0; i < SIGN_NUM; i++) {
        sign = &slotCarDerby_Signs[i];
        sign->state = 0;
        sign->flags = 0;
        sign->time = 0;
        sign->unk0C = 0;
        sign->pos.x = sign->pos.y = sign->pos.z = 0.0f;
        sign->rot.x = sign->rot.y = sign->rot.z = 0.0f;
        sign->scale.x = sign->scale.y = sign->scale.z = 0.0f;
        sign->work[0][0] = sign->work[0][1] = sign->work[0][2] = sign->work[0][3] = 0;
        sign->work[1][0] = sign->work[1][1] = sign->work[1][2] = sign->work[1][3] = 0;
        sign->work[2][0] = sign->work[2][1] = sign->work[2][2] = sign->work[2][3] = 0;
        sign->work[3][0] = sign->work[3][1] = sign->work[3][2] = sign->work[3][3] = 0;
    }
    slotCarDerby_FlatAnimInit(53);
    slotCarDerby_FlatAnimDraw();
    slotCarDerby_StageNo = course;
    slotCarDerby_IsRecordDone = 0;
    if (slotCarDerby_GameKind == 2) {
        slotCarDerby_IsStageMade = 1;
    }
}

/* create the starter */
void slotCarDerby_StarterInit(omObjData *obj) {
    MgPlayerData *data;

    obj->func = slotCarDerby_StarterMain;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    if (slotCarDerby_IsStageMade == 0) {
        obj->model[0] = ModelRead3(0x80000, 0x499);
        obj->model[1] = ModelRead(0x40000C, 0x489);
    } else {
        obj->model[0] = ModelRead3(0x80000, 0x49D);
        obj->model[1] = ModelRead(0x40000C, 0x48D);
    }
    obj->model[2] = ModelRead(0x40000D, 0x49D);
    obj->model[3] = ModelRead(0x40000E, 0x49D);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    Hu3DMotionAttrChange(obj->model[1], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    OBJ_WORK_ALLOC(obj, MgPlayerData);
    data = obj->data;
    // The original takes the wrong size here: the entries are MgPlayerMotion.
    data->motions = HuMemAllocTag(obj->mtncnt * sizeof(MgPlayerData), OM_OBJ_TAG);
    memset(data->motions, 0, obj->mtncnt * sizeof(MgPlayerData));
    data->loopCount = 0xFFFF;
    MgPlayerMotionRegister(obj, 0, 0x80001, 1, 0);
    MgPlayerMotionRegister(obj, 1, 0x80004, 1, 0);
    obj->trans.x = slotCarDerby_StarterPos[slotCarDerby_StageNo].x * 10.0;
    obj->trans.y = slotCarDerby_StarterPos[slotCarDerby_StageNo].y * 10.0;
    obj->trans.z = slotCarDerby_StarterPos[slotCarDerby_StageNo].z * 10.0;
    obj->scale.x = obj->scale.y = obj->scale.z = 2.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    slotCarDerby_WorkPtrSet(obj, slotCarDerby_Signs);
}

/* create the start lights and the record */
void slotCarDerby_SignInit(omObjData *obj) {
    SlotCarSign *sign;
    void *file;
    s32 timeAnim;
    s32 recordAnim;
    s32 time;
    s32 i;

    obj->func = slotCarDerby_SignMain;
    sign = &slotCarDerby_Signs[1];
    slotCarDerby_WorkPtrSet(obj, sign);
    slotCarDerby_RecordTime = GWMgRecordGet(slotCarDerby_RecordReadNos[slotCarDerby_StageNo]);
    slotCarDerby_RecordDigits[4] = slotCarDerby_RecordTime % 3 * 3;
    time = slotCarDerby_RecordTime / 3;
    slotCarDerby_RecordDigits[3] = time % 10;
    time /= 10;
    slotCarDerby_RecordDigits[2] = time % 10;
    time /= 10;
    slotCarDerby_RecordDigits[1] = time % 6;
    time /= 6;
    if (time >= 9) {
        slotCarDerby_RecordDigits[0] = 9;
    } else {
        slotCarDerby_RecordDigits[0] = time;
    }
    slotCarDerby_TimeSprite = SprCreate(DIGIT_NUM, 5);
    file = DataRead(0x43);
    timeAnim = SprAnimRead(file);
    DataClose(file);
    slotCarDerby_RecordSprite = SprCreate(DIGIT_NUM, 5);
    file = DataRead(0x45);
    recordAnim = SprAnimRead(file);
    DataClose(file);
    SprPosSet(slotCarDerby_RecordSprite, 0, 131, 28);
    SprAnimSet(slotCarDerby_RecordSprite, 0, recordAnim, 0);
    HuSprAnmModeSet(slotCarDerby_RecordSprite, 0, HUSPR_ANM_STOP);
    SprBankSet(slotCarDerby_RecordSprite, 0, (s16)slotCarDerby_RecordDigits[0]);
    SprAttrSet(slotCarDerby_RecordSprite, 0, HUSPR_ATTR_XLU);
    SprPosSet(slotCarDerby_TimeSprite, 0, 131, 44);
    SprAnimSet(slotCarDerby_TimeSprite, 0, timeAnim, 0);
    HuSprAnmModeSet(slotCarDerby_TimeSprite, 0, HUSPR_ANM_STOP);
    SprAttrSet(slotCarDerby_TimeSprite, 0, HUSPR_ATTR_XLU);
    for (i = 1; i < DIGIT_NUM; i++) {
        SprAnimSet(slotCarDerby_TimeSprite, i, timeAnim, 0);
        HuSprAnmModeSet(slotCarDerby_TimeSprite, i, HUSPR_ANM_STOP);
        SprPosSet(slotCarDerby_TimeSprite, i, slotCarDerby_DigitXs[i], 0);
        HuSprParentSet(slotCarDerby_TimeSprite, i, 0);
        SprAttrSet(slotCarDerby_TimeSprite, i, HUSPR_ATTR_XLU);
        SprAnimSet(slotCarDerby_RecordSprite, i, recordAnim, 0);
        SprPosSet(slotCarDerby_RecordSprite, i, slotCarDerby_DigitXs[i], 0);
        HuSprParentSet(slotCarDerby_RecordSprite, i, 0);
        SprBankSet(slotCarDerby_RecordSprite, i, (s16)slotCarDerby_RecordDigits[i]);
        HuSprAnmModeSet(slotCarDerby_RecordSprite, i, HUSPR_ANM_STOP);
        SprAttrSet(slotCarDerby_RecordSprite, i, HUSPR_ATTR_XLU);
    }
    SprBankSet(slotCarDerby_TimeSprite, 5, (s16)slotCarDerby_RecordDigits[5]);
    SprBankSet(slotCarDerby_TimeSprite, 6, (s16)slotCarDerby_RecordDigits[6]);
    obj->model[0] = ModelRead3(0x40000F, 0x499);
    obj->model[1] = ModelRead3(0x400010, 0x499);
    obj->model[2] = ModelRead3(0x400011, 0x499);
    obj->model[3] = ModelRead3(0x400012, 0x499);
    for (i = 1; i < 4; i++) {
        Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        HmfModelData[obj->model[i]].motionSpeed *= 0.5;
    }
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 2.0f;
    sign->pos.x = 77.1f;
    sign->pos.y = 1600.8f;
    sign->pos.z = 813.3f;
    obj->trans.x = sign->pos.x = slotCarDerby_SignPos[slotCarDerby_StageNo].x * 10.0;
    obj->trans.y = sign->pos.y = slotCarDerby_SignPos[slotCarDerby_StageNo].y * 10.0;
    obj->trans.z = sign->pos.z = slotCarDerby_SignPos[slotCarDerby_StageNo].z * 10.0;
    for (i = 0; i < 4; i++) {
        Hu3DModelPosSet(obj->model[i], sign->pos.x, sign->pos.y, sign->pos.z);
        Hu3DModelScaleSet(obj->model[i], obj->scale.x, obj->scale.y, obj->scale.z);
    }
}

/* create the smoke and the sparks */
void slotCarDerby_EffectInit(omObjData *obj) {
    SlotCarEffect *effect;
    HuSprRes *anim;
    void *file;
    s32 i;

    obj->func = slotCarDerby_EffectMain;
    slotCarDerby_EffectSprite = SprCreate(EFFECT_NUM, 0);
    file = DataRead(0x40001B);
    slotCarDerby_EffectAnims[2] = SprAnimRead(file);
    DataClose(file);
    file = DataRead(0x40001A);
    slotCarDerby_EffectAnims[0] = SprAnimRead(file);
    DataClose(file);
    file = DataRead(0x40001C);
    slotCarDerby_EffectAnims[1] = SprAnimRead(file);
    DataClose(file);
    slotCarDerby_Effects = HuMemMemoryAllocPerm(EFFECT_NUM * sizeof(SlotCarEffect));
    for (i = 0; i < EFFECT_NUM; i++) {
        effect = &slotCarDerby_Effects[i];
        effect->type = -1;
        effect->time = 0;
        effect->pattern = 0;
        effect->pos.x = effect->pos.y = effect->pos.z = 0.0f;
        effect->rot.x = effect->rot.y = effect->rot.z = 0.0f;
        effect->scale.x = effect->scale.y = effect->scale.z = 1.0f;
        effect->unk2C.x = effect->unk2C.y = effect->unk2C.z = 0.0f;
        anim = SprAnimGet(slotCarDerby_EffectAnims[0]);
        anim->images->centerX = 0;
        anim->images->centerY = 27;
        effect->animNo = slotCarDerby_FlatAnimCreate(slotCarDerby_EffectAnims[0], ANIM_FLAT | ANIM_HIDDEN | ANIM_FILTER_NO(2) | ANIM_STOP);
        SprAttrSet(slotCarDerby_EffectSprite, i, HUSPR_ATTR_BILERP | HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
        HuSprAnmModeSet(slotCarDerby_EffectSprite, i, HUSPR_ANM_STOP);
    }
    slotCarDerby_FlatAnimDraw();
}

/* create the balloons next to the track */
void slotCarDerby_TrackBalloonInit(omObjData *obj) {
    SlotCarBalloon3D *balloon;
    void *file;
    s16 animNo;
    s16 i;

    file = DataRead(0x400019);
    obj->work[0] = SprAnimRead(file);
    DataClose(file);
    balloon = slotCarDerby_TrackBalloons = HuMemMemoryAllocPerm(BALLOON_NUM * sizeof(SlotCarBalloon3D));
    memset(balloon, 0, BALLOON_NUM * sizeof(SlotCarBalloon3D));
    for (i = 0; i < BALLOON_NUM; i++, balloon++) {
        balloon->animNo = animNo = slotCarDerby_FlatAnimCreate(obj->work[0], ANIM_FILTER_NO(2) | ANIM_STOP);
        if (animNo != -1) {
            balloon->angle = ((rand8() << 8) | rand8()) % 360;
            balloon->unk06 = 0;
            balloon->pos.x = slotCarDerby_BalloonPos[i].x * 10.0;
            balloon->pos.y = slotCarDerby_BalloonPos[i].y * 10.0;
            balloon->pos.z = slotCarDerby_BalloonPos[i].z * 10.0;
            if ((slotCarDerby_StageNo == 2) & (i == 3)) {
                balloon->pos.z += 40.0;
            }
            balloon->scale = ((f32)(u8)(rand8() % 100) * 0.01 * 3.0 + 3.0) * 0.5;
            slotCarDerby_FlatAnimPosSet(animNo, balloon->pos.x, balloon->pos.y, balloon->pos.z);
            slotCarDerby_FlatAnimRotSet(animNo, 0.0f, 0.0f, 0.0f);
            slotCarDerby_FlatAnimScaleSet(animNo, 10.0f, 10.0f, 1.0f);
            slotCarDerby_FlatAnimBankSet(animNo, 0);
            slotCarDerby_FlatAnimColorSet(animNo, 255, 255, 255, 255);
        }
    }
    obj->func = slotCarDerby_TrackBalloonMain;
}

/* move the starter */
void slotCarDerby_StarterMain(omObjData *obj) {
    SlotCarSign *sign;

    sign = slotCarDerby_WorkPtrGet(obj);
    switch (slotCarDerby_StageState) {
        case DERBY_GAME_INTRO:
        case DERBY_GAME_COUNTDOWN:
        case DERBY_GAME_RESET:
            if (sign->state == 0) {
                slotCarDerby_SignLampModels[0] = obj->model[2];
                slotCarDerby_SignLampModels[1] = obj->model[3];
                MgPlayerMotionSet(obj, 1);
                if (slotCarDerby_IsStageMade == 0) {
                    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
                }
                HmfModelData[obj->model[0]].motionSpeed = 0.0f;
                HmfModelData[obj->model[1]].motionSpeed = 0.0f;
                sign->flags = 4;
                sign->work[0][0] = 0;
                sign->work[0][1] = 0;
                sign->state = 1;
            }
            break;
        case DERBY_GAME_RACE:
            if (sign->flags & 4) {
                if (sign->time != 0) {
                    if (sign->time >= 150) {
                        MgPlayerMotionSet(obj, 0);
                        Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                        sign->flags = 2;
                        sign->time = 0;
                        sign->state = 0;
                        break;
                    }
                } else {
                    HmfModelData[obj->model[0]].motionSpeed = 1.0f;
                    HmfModelData[obj->model[1]].motionSpeed = 1.0f;
                    sign->work[0][0] = 0;
                    sign->work[0][1] = 0;
                }
                if (omPauseChk() + omAllPauseF == 0 && slotCarDerby_IsRecordStopped == 0) {
                    sign->time++;
                }
            }
            if (slotCarDerby_IsRecordStopped == 0) {
                break;
            }
            // fall through
        case DERBY_GAME_GOAL:
        case DERBY_GAME_END:
            if (slotCarDerby_RecordSaveStep == 1) {
                if (GMesStatGet() == 0) {
                    GMesCreate(GMES_MES_RECORD);
                    slotCarDerby_RecordSaveStep = 2;
                    slotCarDerby_IsRecordDone = 1;
                }
            } else if (sign->state == 0) {
                sign->flags = 4;
                MgPlayerMotionSet(obj, 1);
                if (slotCarDerby_IsStageMade == 0) {
                    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
                }
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionTimeSet(obj->model[1], 0.0f);
                sign->time = 0;
                sign->work[0][0] = 0;
                sign->work[0][1] = 0;
                sign->state = 1;
                if (slotCarDerby_IsNewRecord != 0) {
                    GMesCreate(GMES_MES_GOAL);
                    slotCarDerby_RecordSaveStep = 1;
                    GWMgRecordSet(slotCarDerby_RecordWriteNos[slotCarDerby_StageNo], slotCarDerby_RaceTime);
                } else {
                    GMesCreate(GMES_MES_GOAL);
                    slotCarDerby_IsRecordDone = 1;
                }
            }
            break;
        case DERBY_GAME_EXIT:
            break;
    }
    if (sign->flags == 4) {
        Hu3DModelVtxBlend(obj->model[1], slotCarDerby_SignLampModels[sign->work[0][0]], 1.0f - sindf(sign->work[0][1]));
        if (omPauseChk() + omAllPauseF == 0) {
            sign->work[0][1] += 6;
        }
        if (sign->work[0][1] >= 180) {
            sign->work[0][0] ^= 1;
            sign->work[0][1] = 0;
        }
    }
    MgPlayerMotionUpdate(obj);
}

/* move the start lights and count the time */
void slotCarDerby_SignMain(omObjData *obj) {
    SlotCarSign *sign;
    s16 lightNo;
    s32 digit;
    s32 i;

    sign = slotCarDerby_WorkPtrGet(obj);
    switch (slotCarDerby_StageState) {
        case DERBY_GAME_COUNTDOWN:
            sign->time++;
            if (sign->time < slotCarDerby_SignTimes[sign->state]) {
                break;
            }
            if (sign->state >= 5) {
                sign->state = 5;
                sign->time = 0;
                break;
            }
            sign->time = 0;
            sign->state++;
            for (i = 0; i < 4; i++) {
                Hu3DModelAttrChange(obj->model[i], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
            lightNo = sign->state - 1;
            switch (lightNo) {
                case 0:
                    Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, 0);
                    break;
                case 1:
                case 2:
                    Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
                    break;
                case 3:
                    Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, 0);
                    break;
                case 4:
                default:
                    Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, 0);
                    break;
            }
            break;
        case DERBY_GAME_RACE:
            if (sign->state == 5) {
                sign->state = 0;
                sign->time = 0;
            }
            if (slotCarDerby_IsRecordStopped == 0 && slotCarDerby_TimeDigits[0] != 5) {
                slotCarDerby_RaceTime++;
                slotCarDerby_TimeDigits[4]++;
            }
            if (slotCarDerby_TimeDigits[4] >= 3) {
                slotCarDerby_TimeDigits[4] = 0;
                if (++slotCarDerby_TimeDigits[3] >= 10) {
                    slotCarDerby_TimeDigits[3] = 0;
                    if (++slotCarDerby_TimeDigits[2] >= 10) {
                        slotCarDerby_TimeDigits[2] = 0;
                        if (++slotCarDerby_TimeDigits[1] >= 6) {
                            slotCarDerby_TimeDigits[1] = 0;
                            slotCarDerby_TimeDigits[0]++;
                        }
                    }
                }
            }
            for (i = 0; i < 5; i++) {
                if (i == 4) {
                    digit = slotCarDerby_TimeDigits[0] == 5 ? 0 : (rand8() % 3) + slotCarDerby_TimeDigits[4] * 3;
                    SprBankSet(slotCarDerby_TimeSprite, i, (s16)digit);
                } else {
                    SprBankSet(slotCarDerby_TimeSprite, i, (s16)slotCarDerby_TimeDigits[i]);
                }
            }
            break;
        case DERBY_GAME_GOAL:
        case DERBY_GAME_NOBODY:
        case DERBY_GAME_TIME_UP:
            if (slotCarDerby_RaceTime == slotCarDerby_RecordTime) {
                digit = slotCarDerby_TimeDigits[4] * 3 + 1;
                SprBankSet(slotCarDerby_TimeSprite, 4, (s16)digit);
            } else if (slotCarDerby_RaceTime < slotCarDerby_RecordTime) {
                digit = slotCarDerby_TimeDigits[4] * 3;
                SprBankSet(slotCarDerby_TimeSprite, 4, (s16)digit);
            }
            break;
    }
}

/* move the smoke and the sparks */
void slotCarDerby_EffectMain(omObjData *obj) {
    Vec pos;
    f32 screen[3];
    SlotCarEffect *effect;
    s32 i;

    slotCarDerby_AnimBufferNo = (slotCarDerby_AnimBufferNo + 1) % 3;
    if (slotCarDerby_StageState != DERBY_GAME_EXIT) {
        for (i = 0; i < EFFECT_NUM; i++) {
            effect = &slotCarDerby_Effects[i];
            if (effect->type != -1) {
                pos.x = effect->pos.x;
                pos.y = effect->pos.y + 80.0;
                pos.z = effect->pos.z;
                slotCarDerby_ScreenPosGet(0, &pos, screen);
                switch (effect->type) {
                    case EFFECT_FIRE:
                        effect->scale.x *= 0.8;
                        effect->scale.y *= 0.8;
                        slotCarDerby_FlatAnimScaleSet(effect->animNo, effect->scale.x, effect->scale.y, effect->scale.z);
                        slotCarDerby_FlatAnimBankSet(effect->animNo, effect->pattern);
                        effect->pattern++;
                        if (effect->time == 0) {
                            slotCarDerby_FlatAnimAttrSet(effect->animNo, ANIM_HIDDEN);
                            effect->type = -1;
                            effect->pattern = 0;
                            effect->time = 0;
                        }
                        break;
                    case EFFECT_SMOKE:
                        SprPosSet(slotCarDerby_EffectSprite, i, screen[0], screen[1]);
                        screen[2] += (8 - effect->time) * screen[2] * 0.05;
                        SprScaleSet(slotCarDerby_EffectSprite, i, screen[2] * effect->scale.x, screen[2] * effect->scale.y);
                        SprBankSet(slotCarDerby_EffectSprite, i, (s16)(effect->pattern + 4));
                        effect->pattern++;
                        if (effect->time == 0) {
                            SprAttrSet(slotCarDerby_EffectSprite, i, HUSPR_ATTR_DISPOFF);
                            effect->type = -1;
                        }
                        break;
                    case EFFECT_SPARK:
                        SprPosSet(slotCarDerby_EffectSprite, i, screen[0], screen[1]);
                        screen[2] += (effect->time & 3) * screen[2] * 0.25;
                        SprScaleSet(slotCarDerby_EffectSprite, i, screen[2] * effect->scale.x, screen[2] * effect->scale.y);
                        effect->pattern ^= 1;
                        SprBankSet(slotCarDerby_EffectSprite, i, effect->pattern);
                        if (effect->time == 0) {
                            SprAttrSet(slotCarDerby_EffectSprite, i, HUSPR_ATTR_DISPOFF);
                            effect->type = -1;
                        }
                        break;
                }
                effect->time--;
            }
        }
        slotCarDerby_FlatAnimDraw();
    }
}

/* let the balloons swing */
void slotCarDerby_TrackBalloonMain(omObjData *obj) {
    SlotCarBalloon3D *balloon;
    f32 swing;
    f32 stretch;
    f64 width;
    f64 height;
    s16 animNo;
    s16 angle;
    s16 i;

    balloon = slotCarDerby_TrackBalloons;
    for (i = 0; i < BALLOON_NUM; i++, balloon++) {
        if (balloon->animNo != -1 && balloon->unk02 != -1) {
            animNo = balloon->animNo;
            angle = balloon->angle;
            angle += 8;
            if (angle > 360) {
                angle -= 360;
            }
            swing = sindf(angle);
            stretch = -swing;
            width = (swing * 10.0 * 0.15 + 10.0) * balloon->scale;
            height = (stretch * 10.0 * 0.15 + 10.0) * balloon->scale;
            slotCarDerby_FlatAnimScaleSet(animNo, width, height, 1.0f);
            balloon->angle = angle;
        }
    }
}

/* starts an effect */
void slotCarDerby_EffectAdd(s32 type, Vec *pos, Vec *rot) {
    slotCarDerby_EffectStart(type, pos, rot);
}

/* start an effect */
void slotCarDerby_EffectStart(s32 type, Vec *pos, Vec *rot) {
    SlotCarEffect *effect;
    s32 i;

    for (i = 0; i < EFFECT_NUM; i++) {
        effect = &slotCarDerby_Effects[i];
        if (effect->type == -1) {
            break;
        }
    }
    if (i != EFFECT_NUM) {
        effect->type = type;
        effect->time = 0;
        effect->pattern = 0;
        effect->pos.x = pos->x * 10.0f;
        effect->pos.y = pos->y * 10.0f;
        effect->pos.z = pos->z * 10.0f;
        effect->rot.x = rot->x;
        effect->rot.y = rot->y;
        effect->rot.z = rot->z;
        switch (effect->type) {
            case EFFECT_FIRE:
                slotCarDerby_FlatAnimAttrReset(effect->animNo, ANIM_HIDDEN);
                slotCarDerby_FlatAnimPosSet(effect->animNo, effect->pos.x, effect->pos.y, effect->pos.z);
                slotCarDerby_FlatAnimRotSet(effect->animNo, effect->rot.z, effect->rot.y - 90.0f, effect->rot.x);
                slotCarDerby_FlatAnimColorSet(effect->animNo, 255, 150, 0, 255);
                effect->scale.x = 60.0f;
                effect->scale.y = 20.0f;
                effect->scale.z = 1.0f;
                slotCarDerby_FlatAnimScaleSet(effect->animNo, effect->scale.x, effect->scale.y, effect->scale.z);
                slotCarDerby_FlatAnimSpeedSet(effect->animNo, 4.0f);
                effect->time = 15;
                break;
            case EFFECT_SMOKE:
                HuSprColorAlphaSet(slotCarDerby_EffectSprite, i, 0xFF, 0xFF, 0xFF, 0xFF);
                SprAnimSet(slotCarDerby_EffectSprite, i, slotCarDerby_EffectAnims[effect->type], 0);
                SprAttrReset(slotCarDerby_EffectSprite, i, HUSPR_ATTR_DISPOFF);
                effect->scale.x = 2.5f;
                effect->scale.y = 2.5f;
                effect->scale.z = 1.0f;
                effect->time = 7;
                break;
            case EFFECT_SPARK:
                effect->pos.y += 160.0f;
                HuSprColorAlphaSet(slotCarDerby_EffectSprite, i, 0, 0, 0, 0xFF);
                SprAnimSet(slotCarDerby_EffectSprite, i, slotCarDerby_EffectAnims[effect->type], 0);
                effect->scale.x = 10.0f;
                effect->scale.y = 10.0f;
                effect->scale.z = 1.0f;
                SprAttrReset(slotCarDerby_EffectSprite, i, HUSPR_ATTR_DISPOFF);
                effect->time = 7;
                break;
        }
    }
}

/* keep a pointer in the work bytes of an object */
void slotCarDerby_WorkPtrSet(omObjData *obj, SlotCarSign *sign) {
    obj->work[0] = (u32)sign >> 24;
    obj->work[1] = (u32)sign >> 16;
    obj->work[2] = (u32)sign >> 8;
    obj->work[3] = (u32)sign;
}

/* returns the pointer that is kept in the work bytes */
SlotCarSign *slotCarDerby_WorkPtrGet(omObjData *obj) {
    return (SlotCarSign *)((obj->work[0] << 24) | (obj->work[1] << 16) | (obj->work[2] << 8) | obj->work[3]);
}

/* convert a position to the screen; the z of the result is the scale */
void slotCarDerby_ScreenPosGet(s32 camNo, Vec *pos, f32 *screen) {
    HuCamera *camera = &gCameraList[camNo];
    Mtx lookAt;
    SlotCarMtx mtx;
    Vec eye;
    Vec at;
    Vec up;
    f32 rotX;
    f32 rotY;
    f32 viewX;
    f32 viewY;
    f32 viewZ;
    f32 depth;
    Mtx *m = &mtx.m;

    rotX = CRot.x;
    rotY = CRot.y;
    eye.x = Center.x + sindf(rotY) * cosdf(rotX) * CZoom;
    eye.y = Center.y + -sindf(rotX) * CZoom;
    eye.z = Center.z + cosdf(rotY) * cosdf(rotX) * CZoom;
    at.x = Center.x;
    at.y = Center.y;
    at.z = Center.z;
    up.x = sindf(rotY) * sindf(rotX);
    up.y = cosdf(rotX);
    up.z = cosdf(rotY) * sindf(rotX);
    guLookAt(&lookAt, eye.x, eye.y, eye.z, at.x, at.y, at.z, up.x, up.y, up.z);
    HuMtxTrans(m, pos->x, pos->y, pos->z);
    guMtxCatL(m, &lookAt, m);
    viewX = ((mtx.part.i[3][0] << 16) | mtx.part.f[3][0]) >> 16;
    viewY = ((mtx.part.i[3][1] << 16) | mtx.part.f[3][1]) >> 16;
    viewZ = ((mtx.part.i[3][2] << 16) | mtx.part.f[3][2]) >> 16;
    depth = fabsf(viewZ * sindf(gCameraList[camNo].fov / 2.0) / cosdf(gCameraList[camNo].fov / 2.0));
    if (depth != 0.0) {
        screen[0] = (s16)(camera->viewports[Hu3DCamBufNo].vp.vscale[0] / 4.0 * viewX / depth / 1.3333333730697632) + camera->viewports[Hu3DCamBufNo].vp.vtrans[0] / 4.0;
        screen[1] = (s16)(camera->viewports[Hu3DCamBufNo].vp.vscale[1] / 4.0 * -viewY / depth) + camera->viewports[Hu3DCamBufNo].vp.vtrans[1] / 4.0;
        screen[2] = camera->viewports[Hu3DCamBufNo].vp.vscale[1] / 4.0 / depth;
    }
}

/* prepare memory for flat animations in the 3D picture */
void slotCarDerby_FlatAnimInit(u8 num) {
    SlotCarAnim *anim;
    s16 i;

    slotCarDerby_FlatAnimMax = num;
    for (i = 0; i < 3; i++) {
        slotCarDerby_FlatAnimDl[i] = HuMemMemoryAllocPerm(slotCarDerby_FlatAnimMax * (20 * sizeof(Gfx)));
        slotCarDerby_FlatAnimMtx[i] = HuMemMemoryAllocPerm(slotCarDerby_FlatAnimMax * sizeof(Mtx));
    }
    slotCarDerby_FlatAnimModel = Hu3DDisplayListModelCreate(0x499, slotCarDerby_FlatAnimDl[0], 4);
    slotCarDerby_FlatAnims = HuMemMemoryAllocPerm(slotCarDerby_FlatAnimMax * sizeof(SlotCarAnim));
    for (i = 0; i < slotCarDerby_FlatAnimMax; i++) {
        anim = &slotCarDerby_FlatAnims[i];
        anim->texDl = ANIM_FREE;
        anim->type = 0;
        anim->flags = 0;
        anim->animNo = 0;
        anim->a = anim->r = anim->g = anim->b = 255;
        anim->time = 0;
        anim->pattern = 0;
        anim->unk26 = 0;
        anim->speed = 1.0f;
        anim->pos.x = anim->pos.y = anim->pos.z = 0.0f;
        anim->scale.x = anim->scale.y = anim->scale.z = 1.0f;
        anim->rot.x = anim->rot.y = anim->rot.z = 0.0f;
    }
}

/* create a flat animation; returns its number or -1 */
s16 slotCarDerby_FlatAnimCreate(s16 animNo, u8 flags) {
    SlotCarAnim *anim;
    HuSprRes *data;
    HuSprBitmap *frame;
    Gfx *start;
    Gfx *gfx;
    Vtx *verts;
    Vtx *vtx;
    s32 size;
    s16 no;
    s16 w;
    s16 h;
    s16 left;
    s16 top;
    s16 bottom;
    s16 i;

    for (no = 0; no < slotCarDerby_FlatAnimMax; no++) {
        if (slotCarDerby_FlatAnims[no].texDl == ANIM_FREE) {
            break;
        }
    }
    if (no == slotCarDerby_FlatAnimMax) {
        return -1;
    }
    anim = &slotCarDerby_FlatAnims[no];
    anim->animNo = animNo;
    anim->flags = flags;
    start = gfx = HuMemMemoryAllocPerm(0x10000);
    verts = vtx = HuMemMemoryAllocPerm(8 * sizeof(Vtx));
    gDPPipeSync(gfx++);
    data = HuSprResTbl[anim->animNo];
    if (data->pixelBits & 0x8000) {
        gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_NOOP2);
        gDPSetBlendColor(gfx++, 1, 1, 1, 1);
    } else if (anim->a == 255) {
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_TEX_EDGE, G_RM_NOOP2);
        gDPSetCombineMode(gfx++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    } else {
        gDPSetBlendColor(gfx++, 0, 0, 0, 1);
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
        gDPSetCombineLERP(gfx++, TEXEL0, 0, TEXEL0_ALPHA, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, TEXEL0, 0, TEXEL0_ALPHA, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0);
    }
    frame = &data->images[anim->pattern];
    w = frame->width;
    h = frame->height;
    if (data->pixelBits & 0x8000) {
        gDPLoadTextureBlock_4b(gfx++, 0x02000000, G_IM_FMT_I, w, h, 0, G_TX_CLAMP, G_TX_CLAMP, TEX_MASK(w), TEX_MASK(h), G_TX_NOLOD, G_TX_NOLOD);
    } else if (data->pixelBits <= 16) {
        gDPLoadTextureBlock_4b(gfx++, 0x02000000, G_IM_FMT_CI, w, h, 0, G_TX_CLAMP, G_TX_CLAMP, TEX_MASK(w), TEX_MASK(h), G_TX_NOLOD, G_TX_NOLOD);
    } else {
        gDPLoadTextureBlock(gfx++, 0x02000000, G_IM_FMT_CI, G_IM_SIZ_8b, w, h, 0, G_TX_CLAMP, G_TX_CLAMP, TEX_MASK(w), TEX_MASK(h), G_TX_NOLOD, G_TX_NOLOD);
    }
    gSPVertex(gfx++, 0x01000000, 4, 0);
    gSP1Quadrangle(gfx++, 0, 1, 2, 3, 0);
    bottom = -h;
    left = -frame->centerX;
    top = frame->centerY;
    gSPEndDisplayList(gfx++);
    vtx->n.ob[0] = left;
    vtx->n.ob[1] = top;
    vtx->n.ob[2] = 0;
    vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = 255;
    vtx->n.tc[0] = 0;
    vtx->n.tc[1] = 0;
    vtx->n.a = 255;
    vtx++;
    vtx->n.ob[0] = left;
    vtx->n.ob[1] = bottom + top;
    vtx->n.ob[2] = 0;
    vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = 255;
    vtx->n.tc[0] = 0;
    vtx->n.tc[1] = (-bottom - 1) << 6;
    vtx->n.a = 255;
    vtx++;
    vtx->n.ob[0] = w + left;
    vtx->n.ob[1] = bottom + top;
    vtx->n.ob[2] = 0;
    vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = 255;
    vtx->n.tc[0] = (w - 1) << 6;
    vtx->n.tc[1] = (-bottom - 1) << 6;
    vtx->n.a = 255;
    vtx++;
    vtx->n.ob[0] = w + left;
    vtx->n.ob[1] = top;
    vtx->n.ob[2] = 0;
    vtx->n.n[0] = vtx->n.n[1] = vtx->n.n[2] = 255;
    vtx->n.tc[0] = (w - 1) << 6;
    vtx->n.tc[1] = 0;
    vtx->n.a = 255;
    size = (u32)gfx - (u32)start;
    for (i = 0; i < Hu3DBufNum; i++) {
        anim->vtx[i] = HuMemMemoryAllocPerm(8 * sizeof(Vtx));
        bcopy(verts, anim->vtx[i], 8 * sizeof(Vtx));
    }
    anim->texDl = HuMemMemoryAllocPerm(size);
    bcopy(start, anim->texDl, size);
    HuMemMemoryFreePerm(start);
    HuMemMemoryFreePerm(verts);
    start = gfx = HuMemMemoryAllocPerm(0x10000);
    gDPPipeSync(gfx++);
    gDPSetPrimColor(gfx++, 0, 0, anim->r, anim->g, anim->b, anim->a);
    gDPSetTextureFilter(gfx++, slotCarDerby_TexFilters[(anim->flags & ANIM_FILTER) >> 3]);
    if (data->pixelBits & 0x8000) {
        gDPSetTextureLUT(gfx++, G_TT_NONE);
    } else {
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        if (data->pixelBits <= 16) {
            gDPLoadTLUT_pal16(gfx++, 0, data->palette);
        } else {
            gDPLoadTLUT_pal256(gfx++, data->palette);
        }
    }
    gSPSegment(gfx++, 0x02, osVirtualToPhysical(frame->pixels));
    gSPSegment(gfx++, 0x01, osVirtualToPhysical(anim->vtx[0]));
    gSPDisplayList(gfx++, anim->texDl);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    for (i = 0; i < Hu3DBufNum; i++) {
        anim->drawDl[i] = HuMemMemoryAllocPerm(size);
        bcopy(start, anim->drawDl[i], size);
    }
    HuMemMemoryFreePerm(start);
    return no;
}

/* sets the picture of a flat animation */
void slotCarDerby_FlatAnimBankSet(s16 id, s16 value) {
    SlotCarAnim *anim;

    if (id != -1) {
        anim = &slotCarDerby_FlatAnims[id];
        anim->pattern = value;
        anim->time = 0;
    }
}

/* sets the speed of a flat animation */
void slotCarDerby_FlatAnimSpeedSet(s16 id, f32 value) {
    SlotCarAnim *anim;

    if (id != -1) {
        anim = &slotCarDerby_FlatAnims[id];
        anim->speed = value;
    }
}

/* sets the position of a flat animation */
void slotCarDerby_FlatAnimPosSet(s16 id, f32 x, f32 y, f32 z) {
    SlotCarAnim *anim;

    if (id != -1) {
        anim = &slotCarDerby_FlatAnims[id];
        anim->pos.x = x;
        anim->pos.y = y;
        anim->pos.z = z;
    }
}

/* sets the size of a flat animation */
void slotCarDerby_FlatAnimScaleSet(s16 id, f32 x, f32 y, f32 z) {
    SlotCarAnim *anim;

    if (id != -1) {
        anim = &slotCarDerby_FlatAnims[id];
        anim->scale.x = x;
        anim->scale.y = y;
        anim->scale.z = z;
    }
}

/* sets the angle of a flat animation */
void slotCarDerby_FlatAnimRotSet(s16 id, f32 x, f32 y, f32 z) {
    SlotCarAnim *anim;

    if (id != -1) {
        anim = &slotCarDerby_FlatAnims[id];
        anim->rot.x = x;
        anim->rot.y = y;
        anim->rot.z = z;
    }
}

/* sets flags of a flat animation */
void slotCarDerby_FlatAnimAttrSet(s16 id, s32 flags) {
    SlotCarAnim *anim;

    if (id != -1) {
        anim = &slotCarDerby_FlatAnims[id];
        anim->flags = flags | anim->flags;
    }
}

/* clears flags of a flat animation */
void slotCarDerby_FlatAnimAttrReset(s16 id, s32 flags) {
    SlotCarAnim *anim;

    if (id != -1) {
        anim = &slotCarDerby_FlatAnims[id];
        anim->flags &= ~flags;
    }
}

/* sets the color of a flat animation */
void slotCarDerby_FlatAnimColorSet(s16 id, u8 r, u8 g, u8 b, s32 a) {
    SlotCarAnim *anim;

    if (id != -1) {
        anim = &slotCarDerby_FlatAnims[id];
        anim->r = r;
        anim->g = g;
        anim->b = b;
        anim->a = a;
    }
}

/* remove a flat animation */
void slotCarDerby_FlatAnimKill(s16 id) {
    SlotCarAnim *anim;
    s32 i;

    if (id != -1) {
        anim = &slotCarDerby_FlatAnims[id];
        if (anim->texDl != ANIM_FREE) {
            for (i = 0; i < Hu3DBufNum; i++) {
                HuMemMemoryFreePerm(anim->vtx[i]);
                HuMemMemoryFreePerm(anim->drawDl[i]);
            }
            HuMemMemoryFreePerm(anim->texDl);
            anim->texDl = ANIM_FREE;
            anim->hmf = NULL;
            anim->type = 0;
            anim->flags = 0;
            anim->animNo = 0;
            anim->a = anim->r = anim->g = anim->b = 255;
            anim->time = 0;
            anim->pattern = 0;
            anim->unk26 = 0;
            anim->pos.x = anim->pos.y = anim->pos.z = 0.0f;
            anim->scale.x = anim->scale.y = anim->scale.z = 1.0f;
            anim->speed = 1.0f;
        }
    }
}

/* write the display lists of all flat animations and go to their next picture */
void slotCarDerby_FlatAnimMain(void) {
    SlotCarAnim *anim;
    HuSprRes *data;
    HuSprBitmap *frame;
    HuSprCelAnm *cel;
    Gfx *gfx;
    s32 wait;
    s32 num;
    s16 i;
    s16 j;

    for (i = 0; i < slotCarDerby_FlatAnimMax; i++) {
        anim = &slotCarDerby_FlatAnims[i];
        if (anim->texDl == ANIM_FREE || anim->type != 0 || (anim->flags & ANIM_HIDDEN)) {
            continue;
        }
        gfx = anim->drawDl[Hu3DBufNo];
        gDPPipeSync(gfx++);
        gDPSetPrimColor(gfx++, 0, 0, anim->r, anim->g, anim->b, anim->a);
        gDPSetTextureFilter(gfx++, slotCarDerby_TexFilters[(anim->flags & ANIM_FILTER) >> 3]);
        data = HuSprResTbl[anim->animNo];
        frame = &data->images[anim->pattern];
        if (data->pixelBits & 0x8000) {
            gDPSetTextureLUT(gfx++, G_TT_NONE);
        } else {
            gDPSetTextureLUT(gfx++, G_TT_RGBA16);
            if (data->pixelBits <= 16) {
                gDPLoadTLUT_pal16(gfx++, 0, data->palette);
            } else {
                gDPLoadTLUT_pal256(gfx++, data->palette);
            }
        }
        gSPSegment(gfx++, 0x02, osVirtualToPhysical(frame->pixels));
        gSPSegment(gfx++, 0x01, osVirtualToPhysical(anim->vtx[Hu3DBufNo]));
        gSPDisplayList(gfx++, anim->texDl);
        gSPEndDisplayList(gfx++);
        if (anim->flags & ANIM_STOP) {
            continue;
        }
        wait = 8;
        if (data->anims != NULL) {
            cel = data->anims[0];
            wait = (s16)cel->frames[anim->pattern].time;
            num = cel->frameNum;
        } else {
            num = data->imageNum;
        }
        for (j = 0; j < 2; j++) {
            anim->time += anim->speed;
            if (anim->time >= wait) {
                anim->pattern++;
                anim->time -= wait;
                if (anim->pattern + 1 >= num) {
                    if (anim->flags & ANIM_HIDE) {
                        slotCarDerby_FlatAnimAttrSet(i, ANIM_HIDDEN);
                        break;
                    }
                    if (anim->flags & ANIM_KILL) {
                        slotCarDerby_FlatAnimKill(i);
                        break;
                    }
                    if (anim->flags & ANIM_HOLD) {
                        anim->pattern--;
                        break;
                    }
                    anim->pattern = 0;
                }
            }
        }
    }
}

/* write the display list that shows all flat animations */
void slotCarDerby_FlatAnimDraw(void) {
    Mtx lookAt;
    Mtx camMtx;
    HuMtx4F mtx;
    HuMtx4F inverse;
    HuMtx4F scale;
    Vec eye;
    Vec at;
    Vec up;
    SlotCarAnim *anim;
    HmfData *hmf;
    Gfx *gfx;
    Mtx *animMtx;
    f32 rotX;
    f32 rotY;
    s32 i;

    slotCarDerby_FlatAnimMain();
    hmf = HmfModelData[slotCarDerby_FlatAnimModel].hmf;
    hmf->dispList = (Gfx **)&slotCarDerby_FlatAnimDl[slotCarDerby_AnimBufferNo];
    gfx = hmf->dispList[0];
    animMtx = slotCarDerby_FlatAnimMtx[slotCarDerby_AnimBufferNo];
    camMtx = gCameraList->mtxs[Hu3DCamBufNo].lookAtMtx;
    rotX = CRot.x;
    rotY = CRot.y;
    eye.x = Center.x + sindf(rotY) * cosdf(rotX) * CZoom;
    eye.y = Center.y + -sindf(rotX) * CZoom;
    eye.z = Center.z + cosdf(rotY) * cosdf(rotX) * CZoom;
    at.x = Center.x;
    at.y = Center.y;
    at.z = Center.z;
    up.x = sindf(rotY) * sindf(rotX);
    up.y = cosdf(rotX);
    up.z = cosdf(rotY) * sindf(rotX);
    guLookAt(&lookAt, eye.x, eye.y, eye.z, at.x, at.y, at.z, up.x, up.y, up.z);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_FOG | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    gDPSetBlendColor(gfx++, 0, 0, 0, 1);
    gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    for (i = 0; i < slotCarDerby_FlatAnimMax; i++) {
        anim = &slotCarDerby_FlatAnims[i];
        if (anim->texDl == ANIM_FREE || (anim->flags & ANIM_HIDDEN)) {
            continue;
        }
        guMtxL2F(mtx, &lookAt);
        Hu3DMtxTransApply(mtx, anim->pos.x, anim->pos.y, anim->pos.z);
        Hu3DMtxRotApply(mtx, anim->rot.x, anim->rot.y, anim->rot.z);
        Hu3DMtxScaleApply(mtx, anim->scale.x, anim->scale.y, anim->scale.z);
        if (!(anim->flags & ANIM_FLAT)) {
            scale[0][0] = anim->scale.x;
            scale[1][1] = anim->scale.y;
            scale[2][2] = anim->scale.z;
            scale[3][3] = 1.0f;
            scale[0][1] = scale[0][2] = scale[0][3] = scale[1][0] = scale[1][2] = scale[1][3] =
                scale[2][0] = scale[2][1] = scale[2][3] = scale[3][0] = scale[3][1] = scale[3][2] = 0.0f;
            Hu3DMtxRotCancel(mtx, inverse);
            Hu3DMtxCat(scale, inverse, mtx);
        }
        if (anim->type != 0) {
            gSPSegment(gfx++, 0x01, osVirtualToPhysical(anim->hmf->vtxBuf[Hu3DBufNo]));
        }
        HuMtxF2L(mtx, animMtx);
        gSPMatrix(gfx++, osVirtualToPhysical(animMtx++), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPDisplayList(gfx++, anim->drawDl[Hu3DBufNo]);
    }
    gSPMatrix(gfx++, osVirtualToPhysical(&camMtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPEndDisplayList(gfx++);
}

/* remove all flat animations */
void slotCarDerby_FlatAnimClose(void) {
    s32 i;

    for (i = 0; i < slotCarDerby_FlatAnimMax; i++) {
        slotCarDerby_FlatAnimKill(i);
    }
    HuMemMemoryFreePerm(slotCarDerby_FlatAnims);
    for (i = 0; i < 3; i++) {
        HuMemMemoryFreePerm(slotCarDerby_FlatAnimDl[i]);
        HuMemMemoryFreePerm(slotCarDerby_FlatAnimMtx[i]);
    }
}

/* loads a sprite animation */
s16 slotCarDerby_AnimLoad(s32 file) {
    s16 anim;
    void *data;

    data = DataRead(file);
    anim = SprAnimRead(data);
    DataClose(data);
    return anim;
}

/* loads the animations of the speed display */
void slotCarDerby_SpeedLoad(void) {
    slotCarDerby_SpeedAnims[0] = slotCarDerby_AnimLoad(0x40001D);
    slotCarDerby_SpeedAnims[1] = slotCarDerby_AnimLoad(0x43);
    slotCarDerby_SpeedAnims[2] = slotCarDerby_AnimLoad(0x10015);
}

/* create the speed of a player */
void slotCarDerby_SpeedCreate(s32 character, s32 playerNo) {
    s32 files[6] = { 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D };
    HuSprRes *anim;
    HuSprBitmap *frame;
    s16 x;
    s16 y;
    s16 w;
    s16 centerX;
    s16 ofs;
    s32 ofs2;
    s16 group;
    s16 i;

    if (slotCarDerby_IsSpeedLoaded == 0) {
        slotCarDerby_SpeedLoad();
        slotCarDerby_IsSpeedLoaded = 1;
    }
    x = slotCarDerby_SpeedPos[playerNo].x;
    y = slotCarDerby_SpeedPos[playerNo].y;
    slotCarDerby_SpeedFaceAnims[playerNo] = slotCarDerby_AnimLoad(files[character]);
    anim = SprAnimGet(slotCarDerby_SpeedFaceAnims[playerNo]);
    if (playerNo & 1) {
        anim->images->centerX = anim->images->width;
    } else {
        anim->images->centerX = 0;
    }
    frame = SprAnimGet(slotCarDerby_SpeedAnims[2])->images;
    w = frame->width;
    centerX = frame->centerX;
    group = slotCarDerby_SpeedSprites[playerNo] = SprCreate(6, 0);
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            SprPosSet(group, 0, x, y);
            SprAnimSet(group, 0, slotCarDerby_SpeedFaceAnims[playerNo], 0);
        } else if (i < 4) {
            SprAnimSet(group, i, slotCarDerby_SpeedAnims[1], 0);
            if (playerNo & 1) {
                ofs = w + 6;
                ofs2 = i * 12 - 36;
                SprPosSet(group, i, x - ofs + ofs2, y + 16);
            } else {
                ofs = (i - 1) * 12 + 6;
                SprPosSet(group, i, x + ofs, y + 16);
            }
        } else if (i == 4) {
            SprAnimSet(group, 4, slotCarDerby_SpeedAnims[2], 0);
            if (playerNo & 1) {
                ofs = x - (w - centerX);
                SprPosSet(group, 4, ofs, y + 16);
            } else {
                SprPosSet(group, i, x + (s16)(centerX + 36), y + 16);
            }
        } else {
            SprAnimSet(group, i, slotCarDerby_SpeedAnims[0], 0);
            if (playerNo & 1) {
                ofs = w - centerX + 32;
                SprPosSet(group, i, x - ofs + w / 2, y + 16);
            } else {
                ofs = w / 2 + 18;
                SprPosSet(group, i, x + ofs, y + 16);
            }
            SprAttrSet(group, i, HUSPR_ATTR_DISPOFF);
        }
        HuSprAnmModeSet(group, i, HUSPR_ANM_STOP);
        SprBankSet(group, i, 0);
        SprAttrSet(group, i, HUSPR_ATTR_XLU);
    }
    HuSprAnmModeSet(group, 5, HUSPR_ANM_FRAMES);
    HuSprAnmSpeedSet(group, 5, 3.0f);
}

/* show the speed of a player; a negative speed removes it */
void slotCarDerby_SpeedSet(s32 playerNo, f32 speed) {
    s16 digits[3] = { 0, 0, 0 };
    s16 group;
    s16 i;

    group = slotCarDerby_SpeedSprites[playerNo];
    if (group == -1) {
        return;
    }
    if (speed < 0.0 || slotCarDerby_StageState >= DERBY_GAME_GOAL) {
        for (i = 0; i < 6; i++) {
            SprAttrSet(group, i, HUSPR_ATTR_DISPOFF);
        }
        slotCarDerby_SpeedSprites[playerNo] = -1;
        return;
    }
    if (speed > 1.0f) {
        speed = 1.0f;
    }
    if (speed < 0.1f) {
        speed = 0.0f;
    }
    speed *= 200.0f;
    if (speed >= 192.0f) {
        SprAttrSet(group, 1, HUSPR_ATTR_DISPOFF);
        SprAttrSet(group, 2, HUSPR_ATTR_DISPOFF);
        SprAttrSet(group, 3, HUSPR_ATTR_DISPOFF);
        SprAttrSet(group, 4, HUSPR_ATTR_DISPOFF);
        SprAttrReset(group, 5, HUSPR_ATTR_DISPOFF);
    } else {
        speed /= 1.6093f; // from km/h to mph
        while (speed >= 100.0f) {
            speed -= 100.0f;
            digits[0]++;
        }
        while (speed >= 10.0f) {
            speed -= 10.0f;
            digits[1]++;
        }
        digits[2] = speed;
        SprBankSet(group, 1, digits[0]);
        SprBankSet(group, 2, digits[1]);
        SprBankSet(group, 3, digits[2]);
        SprAttrReset(group, 1, HUSPR_ATTR_DISPOFF);
        SprAttrReset(group, 2, HUSPR_ATTR_DISPOFF);
        SprAttrReset(group, 3, HUSPR_ATTR_DISPOFF);
        SprAttrReset(group, 4, HUSPR_ATTR_DISPOFF);
        SprAttrSet(group, 5, HUSPR_ATTR_DISPOFF);
    }
}
