/*
 * Chance Time: the wheels. In Mario Party 3: overlay "chancetime".
 * The left and the right wheel show the faces, the middle one the trade. A list of trades is chosen by the turn
 * and the rank of the player. A wheel turns until the player hits it from below.
 */
#include "common.h"
#include "game/audio.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/object.h"
#include "types.h"
#include "overlays/ovl_34.h"
#include "game/board.h"
#include "libfuncs.h"

#define RANDOM(num) ((rand8() * (num)) >> 8)
#define FACE_NUM 4
#define WHEEL_ITEM_MAX 21
#define DOWN_TIME 16

/* work data of a wheel */
typedef struct WheelWork {
    /* 0x00 */ s8 faceNo;
    /* 0x02 */ s16 face[FACE_NUM];
    /* 0x0A */ s16 itemNo;
    /* 0x0C */ s16 item[WHEEL_ITEM_MAX];
    /* 0x36 */ s16 itemNum;
    /* 0x38 */ f32 rot;
} WheelWork; // sizeof 0x3C
extern s8 chanceTime_IsWheelSoundOn[WHEEL_NUM];
extern s16 chanceTime_WheelSounds[WHEEL_NUM];
extern s16 chanceTime_WheelSoundOffs[WHEEL_NUM];
extern s8 chanceTime_WheelSpeedNo;
extern f32 chanceTime_WheelSpeeds[3];
extern char *chanceTime_FaceTexNames[FACE_NUM];
extern s16 chanceTime_IsKoopaWheelHit;
extern s16 chanceTime_IsWheelHit[WHEEL_NUM];
extern s16 chanceTime_WheelHitTime[WHEEL_NUM];
extern s16 chanceTime_IsWheelDone[WHEEL_NUM];
extern s8 chanceTime_IsWheelEffectOn[WHEEL_NUM];
extern s8 chanceTime_WheelSwingStep[WHEEL_NUM];
extern s8 chanceTime_IsWheelStill[WHEEL_NUM];
extern s8 chanceTime_IsShadowDone[WHEEL_NUM];
extern s8 *chanceTime_WheelItems;
extern s8 chanceTime_WheelHitSide;
extern s8 *chanceTime_TradeList;
extern s16 chanceTime_WheelModel;
extern s8 chanceTime_TradeList1[20];
extern s8 chanceTime_TradeList2[20];
extern s8 chanceTime_TradeList3[20];
extern s8 chanceTime_KoopaTradeList1[10];
extern s8 chanceTime_KoopaTradeList2[10];
extern s8 chanceTime_KoopaTradeList3[10];
extern s16 chanceTime_FirstFaceTex;
void chanceTime_LeftWheelInit(omObjData *obj);
void chanceTime_LeftWheelMain(omObjData *obj);
void chanceTime_MiddleWheelMain(omObjData *obj);
void chanceTime_MiddleWheelInit(omObjData *obj);
void chanceTime_RightWheelMain(omObjData *obj);
void chanceTime_RightWheelInit(omObjData *obj);
void chanceTime_KoopaWheelMain(omObjData *obj);
void chanceTime_KoopaWheelInit(omObjData *obj);
void chanceTime_TradeListInit(void);
s8 *chanceTime_TradeListGet(omObjData *obj);
void chanceTime_WheelInit(omObjData *obj, s8 no);
void chanceTime_WheelMain(omObjData *obj, s8 no);
s16 chanceTime_WheelHitCheck(omObjData *obj, f32 size, omObjData *player);
void chanceTime_WheelShadowInit(omObjData *obj);
void chanceTime_WheelShadowMain(omObjData *obj);

/* loads the model of the wheels */
void chanceTime_WheelModelLoad(void) {
    chanceTime_WheelModel = ModelRead2(0x440001, 0x28D);
}

/* sets up the wheel on the left */
void chanceTime_LeftWheelInit(omObjData *obj) {
    chanceTime_WheelInit(obj, 0);
}

/* one step of the wheel on the left */
void chanceTime_LeftWheelMain(omObjData *obj) {
    chanceTime_WheelMain(obj, 0);
}

/* one step of the wheel in the middle */
void chanceTime_MiddleWheelMain(omObjData *obj) {
    chanceTime_WheelMain(obj, 1);
}

/* sets up the wheel in the middle */
void chanceTime_MiddleWheelInit(omObjData *obj) {
    chanceTime_WheelInit(obj, 1);
}

/* one step of the wheel on the right */
void chanceTime_RightWheelMain(omObjData *obj) {
    chanceTime_WheelMain(obj, 2);
}

/* sets up the wheel on the right */
void chanceTime_RightWheelInit(omObjData *obj) {
    chanceTime_WheelInit(obj, 2);
}

/* one step of the wheel on the right in Bowser's Chance Time */
void chanceTime_KoopaWheelMain(omObjData *obj) {
    if (chanceTime_WheelHitCheck(obj, 80.0f, MgPlayerObjs[0]) != 0 && chanceTime_IsKoopaWheelHit == 0) {
        chanceTime_IsKoopaWheelHit = 1;
    }
    chanceTime_IsWheelStopped[2] = 1;
    chanceTime_RightPlayer = 0;
}

/* sets up the wheel on the right in Bowser's Chance Time */
void chanceTime_KoopaWheelInit(omObjData *obj) {
    chanceTime_WheelInit(obj, 3);
}

/* fills the lists of trades */
void chanceTime_TradeListInit(void) {
    chanceTime_TradeList1[0] = TRADE_LEFT_3_COINS;
    chanceTime_TradeList1[1] = TRADE_RIGHT_3_COINS;
    chanceTime_TradeList1[2] = TRADE_LEFT_20_COINS;
    chanceTime_TradeList1[3] = TRADE_LEFT_20_COINS;
    chanceTime_TradeList1[4] = TRADE_RIGHT_20_COINS;
    chanceTime_TradeList1[5] = TRADE_RIGHT_20_COINS;
    chanceTime_TradeList1[6] = TRADE_LEFT_30_COINS;
    chanceTime_TradeList1[7] = TRADE_RIGHT_30_COINS;
    chanceTime_TradeList1[8] = TRADE_LEFT_STAR;
    chanceTime_TradeList1[9] = TRADE_RIGHT_STAR;
    chanceTime_TradeList1[10] = TRADE_ALL_COINS;
    chanceTime_TradeList1[11] = TRADE_ALL_STARS;
    chanceTime_TradeList1[12] = TRADE_LEFT_20_COINS;
    chanceTime_TradeList1[13] = TRADE_RIGHT_20_COINS;
    chanceTime_TradeList1[14] = TRADE_LEFT_30_COINS;
    chanceTime_TradeList1[15] = TRADE_RIGHT_30_COINS;
    chanceTime_TradeList1[16] = TRADE_LEFT_STAR;
    chanceTime_TradeList1[17] = TRADE_RIGHT_STAR;
    chanceTime_TradeList1[18] = TRADE_ALL_STARS;
    chanceTime_TradeList1[19] = TRADE_ALL_STARS;
    chanceTime_TradeList2[0] = TRADE_LEFT_20_COINS;
    chanceTime_TradeList2[1] = TRADE_LEFT_20_COINS;
    chanceTime_TradeList2[2] = TRADE_RIGHT_20_COINS;
    chanceTime_TradeList2[3] = TRADE_RIGHT_20_COINS;
    chanceTime_TradeList2[4] = TRADE_LEFT_30_COINS;
    chanceTime_TradeList2[5] = TRADE_LEFT_30_COINS;
    chanceTime_TradeList2[6] = TRADE_RIGHT_30_COINS;
    chanceTime_TradeList2[7] = TRADE_RIGHT_30_COINS;
    chanceTime_TradeList2[8] = TRADE_LEFT_STAR;
    chanceTime_TradeList2[9] = TRADE_RIGHT_STAR;
    chanceTime_TradeList2[10] = TRADE_ALL_COINS;
    chanceTime_TradeList2[11] = TRADE_ALL_STARS;
    chanceTime_TradeList2[12] = TRADE_ALL;
    chanceTime_TradeList2[13] = TRADE_LEFT_30_COINS;
    chanceTime_TradeList2[14] = TRADE_RIGHT_30_COINS;
    chanceTime_TradeList2[15] = TRADE_LEFT_STAR;
    chanceTime_TradeList2[16] = TRADE_RIGHT_STAR;
    chanceTime_TradeList2[17] = TRADE_ALL_COINS;
    chanceTime_TradeList2[18] = TRADE_ALL_STARS;
    chanceTime_TradeList2[19] = TRADE_ALL_STARS;
    chanceTime_TradeList3[0] = TRADE_LEFT_20_COINS;
    chanceTime_TradeList3[1] = TRADE_RIGHT_20_COINS;
    chanceTime_TradeList3[2] = TRADE_LEFT_30_COINS;
    chanceTime_TradeList3[3] = TRADE_LEFT_30_COINS;
    chanceTime_TradeList3[4] = TRADE_RIGHT_30_COINS;
    chanceTime_TradeList3[5] = TRADE_RIGHT_30_COINS;
    chanceTime_TradeList3[6] = TRADE_LEFT_STAR;
    chanceTime_TradeList3[7] = TRADE_RIGHT_STAR;
    chanceTime_TradeList3[8] = TRADE_ALL_COINS;
    chanceTime_TradeList3[9] = TRADE_ALL_COINS;
    chanceTime_TradeList3[10] = TRADE_ALL_STARS;
    chanceTime_TradeList3[11] = TRADE_ALL_STARS;
    chanceTime_TradeList3[12] = TRADE_ALL;
    chanceTime_TradeList3[13] = TRADE_LEFT_30_COINS;
    chanceTime_TradeList3[14] = TRADE_RIGHT_30_COINS;
    chanceTime_TradeList3[15] = TRADE_LEFT_STAR;
    chanceTime_TradeList3[16] = TRADE_RIGHT_STAR;
    chanceTime_TradeList3[17] = TRADE_ALL_COINS;
    chanceTime_TradeList3[18] = TRADE_ALL_STARS;
    chanceTime_TradeList3[19] = TRADE_ALL;
    chanceTime_KoopaTradeList1[0] = TRADE_LEFT_3_COINS;
    chanceTime_KoopaTradeList1[1] = TRADE_LEFT_10_COINS;
    chanceTime_KoopaTradeList1[2] = TRADE_LEFT_20_COINS;
    chanceTime_KoopaTradeList1[3] = TRADE_LEFT_30_COINS;
    chanceTime_KoopaTradeList1[4] = TRADE_LEFT_3_COINS;
    chanceTime_KoopaTradeList1[5] = TRADE_LEFT_10_COINS;
    chanceTime_KoopaTradeList1[6] = TRADE_LEFT_20_COINS;
    chanceTime_KoopaTradeList1[7] = TRADE_LEFT_30_COINS;
    chanceTime_KoopaTradeList1[8] = TRADE_LEFT_10_COINS;
    chanceTime_KoopaTradeList1[9] = TRADE_LEFT_20_COINS;
    chanceTime_KoopaTradeList2[0] = TRADE_LEFT_3_COINS;
    chanceTime_KoopaTradeList2[1] = TRADE_LEFT_10_COINS;
    chanceTime_KoopaTradeList2[2] = TRADE_LEFT_20_COINS;
    chanceTime_KoopaTradeList2[3] = TRADE_LEFT_30_COINS;
    chanceTime_KoopaTradeList2[4] = TRADE_LEFT_40_COINS;
    chanceTime_KoopaTradeList2[5] = TRADE_LEFT_10_COINS;
    chanceTime_KoopaTradeList2[6] = TRADE_LEFT_20_COINS;
    chanceTime_KoopaTradeList2[7] = TRADE_LEFT_30_COINS;
    chanceTime_KoopaTradeList2[8] = TRADE_LEFT_20_COINS;
    chanceTime_KoopaTradeList2[9] = TRADE_LEFT_30_COINS;
    chanceTime_KoopaTradeList3[0] = TRADE_LEFT_10_COINS;
    chanceTime_KoopaTradeList3[1] = TRADE_LEFT_20_COINS;
    chanceTime_KoopaTradeList3[2] = TRADE_LEFT_30_COINS;
    chanceTime_KoopaTradeList3[3] = TRADE_LEFT_40_COINS;
    chanceTime_KoopaTradeList3[4] = TRADE_LEFT_20_COINS;
    chanceTime_KoopaTradeList3[5] = TRADE_LEFT_30_COINS;
    chanceTime_KoopaTradeList3[6] = TRADE_LEFT_40_COINS;
    chanceTime_KoopaTradeList3[7] = TRADE_LEFT_20_COINS;
    chanceTime_KoopaTradeList3[8] = TRADE_LEFT_30_COINS;
    chanceTime_KoopaTradeList3[9] = TRADE_LEFT_40_COINS;
}

/* picks a list of trades by the turn and the rank of the player */
s8 *chanceTime_TradeListGet(omObjData *obj) {
    s8 phase = 0;
    s32 rank;

    switch (GwSystem.current_game_length) {
        case 0:
            if (GwSystem.current_turn < 6) {
                phase = 0;
            } else if (GwSystem.current_turn < 16) {
                phase = 1;
            } else {
                phase = 2;
            }
            break;
        case 1:
            if (GwSystem.current_turn < 11) {
                phase = 0;
            } else if (GwSystem.current_turn < 21) {
                phase = 1;
            } else {
                phase = 2;
            }
            break;
        case 2:
            if (GwSystem.current_turn < 16) {
                phase = 0;
            } else if (GwSystem.current_turn < 36) {
                phase = 1;
            } else {
                phase = 2;
            }
            break;
    }
    rank = MBPlayerRankGet(((MgPlayerData *)MgPlayerObjs[0]->data)->playerNo);
    switch (phase) {
        case 0:
            if (chanceTime_IsKoopaTime != 0) {
                return chanceTime_KoopaTradeList1;
            } else {
                return chanceTime_TradeList1;
            }
        case 1:
            if (chanceTime_IsKoopaTime != 0) {
                if (rank == 1) {
                    return chanceTime_KoopaTradeList3;
                }
                if (rank == 4) {
                    return chanceTime_KoopaTradeList1;
                }
                return chanceTime_KoopaTradeList2;
            }
            if (rank == 1) {
                return chanceTime_TradeList1;
            }
            return chanceTime_TradeList2;
        case 2:
            if (chanceTime_IsKoopaTime != 0) {
                if (rank < 3) {
                    return chanceTime_KoopaTradeList3;
                }
                return chanceTime_KoopaTradeList2;
            }
            return chanceTime_TradeList3;
        default:
            if (chanceTime_IsKoopaTime != 0) {
                return chanceTime_KoopaTradeList2;
            }
            return chanceTime_TradeList2;
    }
}

/* sets up a wheel; 3 is the right one in Bowser's Chance Time */
void chanceTime_WheelInit(omObjData *obj, s8 no) {
    MgObjWork *work;
    WheelWork *wheel;
    void *data;
    s8 i;
    s8 item;
    s8 face;
    s8 ofs;

    chanceTime_TradeListInit();
    chanceTime_WheelItems = chanceTime_TradeListGet(MgPlayerObjs[0]);
    obj->model[0] = Hu3DModelLink(chanceTime_WheelModel);
    obj->model[1] = ModelRead2(0x440001, 0x6A9);
    obj->model[2] = ModelRead3(12, 0x2CD);
    switch (no) {
        case 0:
            obj->trans.x = -140.0f;
            break;
        case 1:
            obj->trans.x = 0.0f;
            break;
        case 2:
        case 3:
            obj->trans.x = 140.0f;
            break;
    }
    obj->trans.y = 240.0f;
    obj->trans.z = 1400.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.5f;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 0.8f, 0.8f, 0.8f);
    Hu3DModelRotSet(obj->model[1], 90.0f, 0.0f, 0.0f);
    work = obj->data = HuMemAllocTag(sizeof(MgObjWork), OM_OBJ_TAG);
    memset(work, 0, sizeof(MgObjWork));
    work->type = 1;
    switch (no) {
        case 0:
            work->no = 2;
            break;
        case 1:
            work->no = 1;
            break;
        case 2:
        case 3:
            work->no = 3;
            break;
    }
    work->work = HuMemAllocTag(sizeof(WheelWork), OM_OBJ_TAG);
    memset(work->work, 0, sizeof(WheelWork));
    wheel = work->work;
    switch (no) {
        case 0:
            data = DataRead(0x440002);
            wheel->face[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, chanceTime_FaceTexNames[0]);
            chanceTime_FirstFaceTex = wheel->face[0];
            HmfAnimFlagSet(wheel->face[0], HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
            HuMemMemoryFreePerm(data);
            break;
        case 1:
            data = DataRead(0x440003);
            wheel->face[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, chanceTime_FaceTexNames[0]);
            HuMemMemoryFreePerm(data);
            break;
    }
    if (no != 3) {
        for (i = 0; i < FACE_NUM; i++) {
            if (no == 1) {
                wheel->face[i] = HmfAnimLink(HmfModelData[obj->model[1]].hmf, wheel->face[0], 0, chanceTime_FaceTexNames[i]);
            } else {
                wheel->face[i] = HmfAnimLink(HmfModelData[obj->model[1]].hmf, chanceTime_FirstFaceTex, 0, chanceTime_FaceTexNames[i]);
            }
            HmfAnimFlagSet(wheel->face[i], HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
        }
        Hu3DModelRemakeStatic(obj->model[1]);
        Hu3DModelDynamicFree(obj->model[1]);
        if (no == 1) {
            if (chanceTime_IsKoopaTime != 0) {
                wheel->itemNum = 10;
            } else {
                wheel->itemNum = 20;
            }
            for (i = 0; i < wheel->itemNum; i++) {
                wheel->item[i] = chanceTime_WheelItems[i];
            }
            wheel->rot = 0.0f;
            wheel->itemNo = 2;
            wheel->faceNo = 2;
            item = 0;
            ofs = 0;
            for (i = 0, face = 0; i < FACE_NUM; i++) {
                item = (item < wheel->itemNum) ? item : 0;
                face &= 3;
                HmfAnimBankSet(wheel->face[face], wheel->item[item]);
                face--;
                item++;
            }
            HmfModelData[obj->model[1]].rot.x += ofs * 90;
            HmfModelData[obj->model[1]].rot.x = (s32)HmfModelData[obj->model[1]].rot.x % 360;
        } else {
            for (i = 0; i < MAX_PLAYERS; i++) {
                wheel->item[i] = gPlayers[i].character;
            }
            wheel->rot = 0.0f;
            wheel->itemNum = MAX_PLAYERS;
            wheel->faceNo = 2;
            wheel->itemNo = 2;
            if (RANDOM(10) < 5) {
                item = 2;
                ofs = 2;
            } else {
                item = 0;
                ofs = 0;
            }
            for (i = 0, face = ofs; i < FACE_NUM; i++) {
                item &= 3;
                face &= 3;
                HmfAnimBankSet(wheel->face[face], wheel->item[item]);
                face--;
                item++;
            }
            wheel->itemNo += ofs;
            if (wheel->itemNo >= wheel->itemNum) {
                wheel->itemNo -= wheel->itemNum;
            }
            wheel->faceNo = (wheel->faceNo - ofs) & 3;
            HmfModelData[obj->model[1]].rot.x += wheel->itemNo * 90;
            HmfModelData[obj->model[1]].rot.x = (s32)HmfModelData[obj->model[1]].rot.x % 360;
        }
    } else {
        for (i = 0; i < FACE_NUM; i++) {
            wheel->face[i] = HmfAnimLink(HmfModelData[obj->model[1]].hmf, chanceTime_FirstFaceTex, 0, chanceTime_FaceTexNames[i]);
            HmfAnimFlagSet(wheel->face[i], HMFANIM_ATTR_STOP, HMFANIM_ATTR_STOP);
        }
        Hu3DModelRemakeStatic(obj->model[1]);
        Hu3DModelDynamicFree(obj->model[1]);
        for (i = 0; i < FACE_NUM; i++) {
            HmfAnimBankSet(wheel->face[i], 6);
        }
    }
    switch (no) {
        case 0:
            obj->func = chanceTime_LeftWheelMain;
            break;
        case 1:
            obj->func = chanceTime_MiddleWheelMain;
            break;
        case 2:
            obj->func = chanceTime_RightWheelMain;
            break;
        case 3:
            obj->func = chanceTime_KoopaWheelMain;
            break;
    }
}

/* a wheel turns until the player hits it */
void chanceTime_WheelMain(omObjData *obj, s8 no) {
    WheelWork *wheel = ((MgObjWork *)obj->data)->work;
    omObjData *player = MgPlayerObjs[0];
    WheelWork *other;
    s16 i;
    s16 j;
    s16 seNo;

    chanceTime_TradeListInit();
    chanceTime_TradeList = chanceTime_TradeListGet(player);
    if (chanceTime_IsPlayerOnGround == 1) {
        if (chanceTime_WheelHitCheck(obj, 80.0f, player) != 0 && chanceTime_IsWheelHit[no] == 0) {
            chanceTime_IsWheelHit[no] = 1;
        }
    }
    if (chanceTime_IsWheelDone[no] == 0) {
        if (chanceTime_IsWheelTurnOn == 1 && chanceTime_IsWheelStill[no] == 0) {
            switch (no) {
                case 0:
                case 1:
                    if (chanceTime_IsKoopaTime != 0) {
                        HmfModelData[obj->model[1]].rot.x += chanceTime_WheelSpeeds[2];
                        break;
                    }
                case 2:
                    HmfModelData[obj->model[1]].rot.x += chanceTime_WheelSpeeds[chanceTime_WheelSpeedNo];
                    break;
            }
            if (HmfModelData[obj->model[1]].rot.x >= 360.0f) {
                HmfModelData[obj->model[1]].rot.x -= 360.0f;
            }
            switch (no) {
                case 0:
                case 1:
                    if (chanceTime_IsKoopaTime != 0) {
                        wheel->rot += chanceTime_WheelSpeeds[2];
                        break;
                    }
                case 2:
                    wheel->rot += chanceTime_WheelSpeeds[chanceTime_WheelSpeedNo];
                    break;
            }
            if (wheel->rot >= 90.0f) {
                wheel->faceNo = (wheel->faceNo - 1) & 3;
                wheel->rot -= 90.0f;
                wheel->itemNo++;
                if (wheel->itemNo >= wheel->itemNum) {
                    wheel->itemNo = 0;
                }
                HmfAnimBankSet(wheel->face[wheel->faceNo], wheel->item[wheel->itemNo]);
            }
            switch (no) {
                case 0:
                    if (chanceTime_IsWheelSoundOn[0] == 0) {
                        if (chanceTime_IsKoopaTime != 0) {
                            chanceTime_WheelSounds[0] = HuAudFXPlay(0x2E2);
                        } else {
                            chanceTime_WheelSounds[0] = HuAudFXPlay(0x2E0);
                        }
                        chanceTime_IsWheelSoundOn[0] = 1;
                        chanceTime_WheelSoundOffs[0] = 1;
                    }
                    break;
                case 2:
                    if (chanceTime_IsWheelSoundOn[2] == 0) {
                        chanceTime_WheelSounds[2] = HuAudFXPlay(0x2E0);
                        chanceTime_IsWheelSoundOn[2] = 1;
                        chanceTime_WheelSoundOffs[2] = 1;
                    }
                    break;
                case 1:
                    if (chanceTime_IsWheelSoundOn[1] == 0) {
                        if (chanceTime_IsKoopaTime != 0) {
                            chanceTime_WheelSounds[1] = HuAudFXPlay(0x2E2);
                        } else {
                            chanceTime_WheelSounds[1] = HuAudFXPlay(0x2E0);
                        }
                        chanceTime_IsWheelSoundOn[1] = 1;
                        chanceTime_WheelSoundOffs[1] = 1;
                    }
                    break;
            }
        }
        if (chanceTime_IsWheelHit[no] == 1) {
            if (chanceTime_WheelHitTime[no] <= DOWN_TIME) {
                HmfModelData[obj->model[1]].pos.y = sindf(chanceTime_WheelHitTime[no] / 16.0f * 180.0f) * 100.0f + 240.0f;
                if (chanceTime_IsWheelEffectOn[no] == 0) {
                    MgPlayerEffectPlay(obj, 2, obj->trans.x, obj->trans.y - 100.0f, obj->trans.z, 0.0f, 0.0f);
                    chanceTime_IsWheelEffectOn[no] = 1;
                    if (MgPlayerObjs[0]->trans.x < HmfModelData[obj->model[1]].pos.x) {
                        chanceTime_WheelHitSide = 0;
                    } else {
                        chanceTime_WheelHitSide = 1;
                    }
                }
                if (chanceTime_WheelHitTime[no] >= 3) {
                    switch (chanceTime_WheelSwingStep[no]) {
                        case 0:
                            if (chanceTime_WheelHitSide == 0) {
                                HmfModelData[obj->model[1]].rot.z += 5.0f;
                            } else {
                                HmfModelData[obj->model[1]].rot.z -= 5.0f;
                            }
                            if (chanceTime_WheelHitTime[no] == 4) {
                                chanceTime_WheelSwingStep[no]++;
                            }
                            break;
                        case 1:
                            if (chanceTime_WheelHitSide == 0) {
                                HmfModelData[obj->model[1]].rot.z -= 5.0f;
                            } else {
                                HmfModelData[obj->model[1]].rot.z += 5.0f;
                            }
                            if (chanceTime_WheelHitTime[no] == 12) {
                                chanceTime_WheelSwingStep[no]++;
                            }
                            break;
                        case 2:
                            if (chanceTime_WheelHitSide == 0) {
                                HmfModelData[obj->model[1]].rot.z += 5.0f;
                            } else {
                                HmfModelData[obj->model[1]].rot.z -= 5.0f;
                            }
                            if (chanceTime_WheelHitTime[no] == DOWN_TIME) {
                                HmfModelData[obj->model[1]].rot.z = 0.0f;
                                chanceTime_WheelSwingStep[no]++;
                            }
                            break;
                    }
                }
                if (chanceTime_IsWheelStill[no] == 0) {
                    switch (no) {
                        case 0:
                            chanceTime_WheelSoundOffs[0] = 2;
                            break;
                        case 1:
                            chanceTime_WheelSoundOffs[1] = 2;
                            break;
                        case 2:
                            chanceTime_WheelSoundOffs[2] = 2;
                            break;
                    }
                    if (HmfModelData[obj->model[1]].rot.x - (s32)(HmfModelData[obj->model[1]].rot.x / 90.0f) * 90 >= 45.0f) {
                        HmfModelData[obj->model[1]].rot.x = (s32)(HmfModelData[obj->model[1]].rot.x / 90.0f + 1.0f) * 90;
                        wheel->faceNo = (wheel->faceNo - 1) & 3;
                        wheel->itemNo++;
                        if (wheel->itemNo >= wheel->itemNum) {
                            wheel->itemNo = 0;
                        }
                        HmfAnimBankSet(wheel->face[wheel->faceNo], wheel->item[wheel->itemNo]);
                    }
                    if (no == 1) {
                        wheel->itemNo -= 2;
                        if (wheel->itemNo < 0) {
                            wheel->itemNo += wheel->itemNum;
                        }
                    }
                    switch (no) {
                        case 0:
                            chanceTime_LeftPlayer = wheel->item[wheel->itemNo];
                            if (chanceTime_RightPlayer == 0xFF) {
                                other = ((MgObjWork *)chanceTime_WheelObjs[2]->data)->work;
                                other->itemNum = 3;
                                if (other->itemNo >= 3) {
                                    other->itemNo = 0;
                                }
                                for (j = 0, i = 0; i < MAX_PLAYERS; i++) {
                                    if (chanceTime_LeftPlayer != gPlayers[i].character) {
                                        other->item[j++] = gPlayers[i].character;
                                    }
                                }
                            }
                            for (i = 0; i < MAX_PLAYERS; i++) {
                                if (chanceTime_LeftPlayer == gPlayers[i].character) {
                                    chanceTime_LeftPlayer = i;
                                    break;
                                }
                            }
                            for (i = 0; i < MAX_PLAYERS; i++) {
                                if (chanceTime_LeftPlayer == chanceTime_OtherPlayers[i]) {
                                    break;
                                }
                            }
                            chanceTime_TradePlayers[0] = i;
                            omVibrate(chanceTime_LeftPlayer, 2, 2, 20);
                            if (chanceTime_IsKoopaTime != 0) {
                                seNo = chanceTime_WheelSpeedNo + 1;
                            } else {
                                seNo = chanceTime_WheelSpeedNo;
                            }
                            switch (seNo) {
                                case 0:
                                    if (chanceTime_IsKoopaTime != 0) {
                                        HuAudFXPlay(0x2E3);
                                    } else {
                                        HuAudFXPlay(0x2E6);
                                    }
                                    break;
                                case 1:
                                    if (chanceTime_IsKoopaTime != 0) {
                                        HuAudFXPlay(0x2E4);
                                    } else {
                                        HuAudFXPlay(0x2E7);
                                    }
                                    break;
                                default:
                                    if (chanceTime_IsKoopaTime != 0) {
                                        HuAudFXPlay(0x2E5);
                                    } else {
                                        HuAudFXPlay(0x2E8);
                                    }
                                    break;
                            }
                            break;
                        case 2:
                            chanceTime_RightPlayer = wheel->item[wheel->itemNo];
                            if (chanceTime_LeftPlayer == 0xFF) {
                                other = ((MgObjWork *)chanceTime_WheelObjs[0]->data)->work;
                                other->itemNum = 3;
                                if (other->itemNo >= 3) {
                                    other->itemNo = 0;
                                }
                                for (j = 0, i = 0; i < MAX_PLAYERS; i++) {
                                    if (chanceTime_RightPlayer != gPlayers[i].character) {
                                        other->item[j++] = gPlayers[i].character;
                                    }
                                }
                            }
                            for (i = 0; i < MAX_PLAYERS; i++) {
                                if (chanceTime_RightPlayer == gPlayers[i].character) {
                                    chanceTime_RightPlayer = i;
                                    break;
                                }
                            }
                            for (i = 0; i < MAX_PLAYERS; i++) {
                                if (chanceTime_RightPlayer == chanceTime_OtherPlayers[i]) {
                                    break;
                                }
                            }
                            chanceTime_TradePlayers[1] = i;
                            omVibrate(chanceTime_RightPlayer, 2, 2, 20);
                            switch (chanceTime_WheelSpeedNo) {
                                case 0:
                                    if (chanceTime_IsKoopaTime != 0) {
                                        HuAudFXPlay(0x2E3);
                                    } else {
                                        HuAudFXPlay(0x2E6);
                                    }
                                    break;
                                case 1:
                                    if (chanceTime_IsKoopaTime != 0) {
                                        HuAudFXPlay(0x2E4);
                                    } else {
                                        HuAudFXPlay(0x2E7);
                                    }
                                    break;
                                default:
                                    if (chanceTime_IsKoopaTime != 0) {
                                        HuAudFXPlay(0x2E5);
                                    } else {
                                        HuAudFXPlay(0x2E8);
                                    }
                                    break;
                            }
                            break;
                        case 1:
                            chanceTime_TradeKind = wheel->item[wheel->itemNo];
                            if (chanceTime_IsKoopaTime != 0) {
                                seNo = chanceTime_WheelSpeedNo + 1;
                            } else {
                                seNo = chanceTime_WheelSpeedNo;
                            }
                            switch (seNo) {
                                case 0:
                                    if (chanceTime_IsKoopaTime != 0) {
                                        HuAudFXPlay(0x2E3);
                                    } else {
                                        HuAudFXPlay(0x2E6);
                                    }
                                    break;
                                case 1:
                                    if (chanceTime_IsKoopaTime != 0) {
                                        HuAudFXPlay(0x2E4);
                                    } else {
                                        HuAudFXPlay(0x2E7);
                                    }
                                    break;
                                default:
                                    if (chanceTime_IsKoopaTime != 0) {
                                        HuAudFXPlay(0x2E5);
                                    } else {
                                        HuAudFXPlay(0x2E8);
                                    }
                                    break;
                            }
                            if (chanceTime_TradeKind == TRADE_ALL) {
                                omVibrate(0, 2, 2, 20);
                                omVibrate(1, 2, 2, 20);
                                omVibrate(2, 2, 2, 20);
                                omVibrate(3, 2, 2, 20);
                            }
                            break;
                    }
                    chanceTime_IsWheelStill[no] = 1;
                }
            } else {
                HmfModelData[obj->model[1]].pos.y = 240.0f;
            }
            HmfModelData[obj->model[1]].rot.x = (s32)(HmfModelData[obj->model[1]].rot.x / 90.0f) * 90;
            if (HmfModelData[obj->model[1]].rot.x >= 360.0f) {
                HmfModelData[obj->model[1]].rot.x -= 360.0f;
            }
            if (chanceTime_WheelHitTime[no] > DOWN_TIME) {
                chanceTime_IsWheelDone[no] = 1;
                chanceTime_IsWheelHit[no] = 0;
                chanceTime_IsPlayerOnGround = 0;
                switch (no) {
                    case 0:
                        if (chanceTime_WheelSoundOffs[1] != 1 && chanceTime_WheelSoundOffs[2] != 1) {
                            HuAudFXStop(chanceTime_WheelSounds[0]);
                        } else if (chanceTime_IsKoopaTime == 0) {
                            HuAudFXStop(chanceTime_WheelSounds[0]);
                            switch (chanceTime_WheelSpeedNo) {
                                case 0:
                                    chanceTime_WheelSounds[0] = HuAudFXPlay(0x2E1);
                                    break;
                                case 1:
                                    chanceTime_WheelSounds[0] = HuAudFXPlay(0x2E2);
                                    break;
                            }
                        }
                        chanceTime_IsWheelStopped[0] = 1;
                        break;
                    case 2:
                        if (chanceTime_WheelSoundOffs[0] != 1 && chanceTime_WheelSoundOffs[1] != 1) {
                            HuAudFXStop(chanceTime_WheelSounds[2]);
                        } else {
                            HuAudFXStop(chanceTime_WheelSounds[2]);
                            switch (chanceTime_WheelSpeedNo) {
                                case 0:
                                    chanceTime_WheelSounds[2] = HuAudFXPlay(0x2E1);
                                    break;
                                case 1:
                                    chanceTime_WheelSounds[2] = HuAudFXPlay(0x2E2);
                                    break;
                            }
                        }
                        chanceTime_IsWheelStopped[2] = 1;
                        break;
                    case 1:
                        if (chanceTime_WheelSoundOffs[0] != 1 && chanceTime_WheelSoundOffs[2] != 1) {
                            HuAudFXStop(chanceTime_WheelSounds[1]);
                        } else if (chanceTime_IsKoopaTime == 0) {
                            HuAudFXStop(chanceTime_WheelSounds[1]);
                            switch (chanceTime_WheelSpeedNo) {
                                case 0:
                                    chanceTime_WheelSounds[1] = HuAudFXPlay(0x2E1);
                                    break;
                                case 1:
                                    chanceTime_WheelSounds[1] = HuAudFXPlay(0x2E2);
                                    break;
                            }
                        }
                        chanceTime_IsWheelStopped[1] = 1;
                        break;
                }
                chanceTime_WheelSpeedNo++;
            }
            chanceTime_WheelHitTime[no]++;
        }
    }
}

/* does the player touch the wheel? */
s16 chanceTime_WheelHitCheck(omObjData *obj, f32 size, omObjData *player) {
    MgPlayerData *data = player->data;
    Vec diff;
    f32 half;

    diff.x = player->trans.x - obj->trans.x;
    diff.y = player->trans.y + data->height + 10.0f - obj->trans.y;
    diff.z = player->trans.z - obj->trans.z;
    half = size / 2.0f;
    if (-half < diff.x && diff.x < half && -half < diff.z && diff.z < half && -half < diff.y && diff.y < half) {
        return 1;
    }
    return 0;
}

/* makes the shadows of the wheels */
void chanceTime_WheelShadowInit(omObjData *obj) {
    obj->model[0] = ModelRead2(0x440000, 0x2B9);
    obj->trans.x = -140.0f;
    obj->trans.y = 3.0f;
    obj->trans.z = 1400.0f;
    obj->scale.x = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.z = 1.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    obj->model[1] = Hu3DModelLink(obj->model[0]);
    Hu3DModelPosSet(obj->model[1], 0.0f, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    obj->model[2] = Hu3DModelLink(obj->model[0]);
    Hu3DModelPosSet(obj->model[2], 140.0f, obj->trans.y, obj->trans.z);
    Hu3DModelScaleSet(obj->model[2], obj->scale.x, obj->scale.y, obj->scale.z);
    obj->func = chanceTime_WheelShadowMain;
}

/* a shadow gets smaller while its wheel is pushed up */
void chanceTime_WheelShadowMain(omObjData *obj) {
    f32 scale;

    if (chanceTime_IsShadowDone[0] == 0 && chanceTime_IsWheelHit[0] == 1) {
        scale = 1.0f - sindf(chanceTime_WheelHitTime[0] / 16.0f * 180.0f) * 0.5f;
        obj->scale.x = obj->scale.y = obj->scale.z = scale;
        if (chanceTime_WheelHitTime[0] == DOWN_TIME) {
            chanceTime_IsShadowDone[0] = 1;
        }
    } else if (chanceTime_IsShadowDone[1] == 0 && chanceTime_IsWheelHit[1] == 1) {
        scale = 1.0f - sindf(chanceTime_WheelHitTime[1] / 16.0f * 180.0f) * 0.5f;
        Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
        if (chanceTime_WheelHitTime[1] == DOWN_TIME) {
            chanceTime_IsShadowDone[1] = 1;
        }
    } else if (chanceTime_IsShadowDone[2] == 0 && chanceTime_IsWheelHit[2] == 1) {
        scale = 1.0f - sindf(chanceTime_WheelHitTime[2] / 16.0f * 180.0f) * 0.5f;
        Hu3DModelScaleSet(obj->model[2], scale, scale, scale);
        if (chanceTime_WheelHitTime[2] == DOWN_TIME) {
            // The original means [2].
            chanceTime_IsShadowDone[1] = 1;
        }
    }
}

const char chanceTime_FaceTexName3[] = "tex3_DEF";
const char chanceTime_FaceTexName2[] = "tex2_DEF";
const char chanceTime_FaceTexName1[] = "tex1_DEF";
const char chanceTime_FaceTexName0[] = "tex0_DEF";
