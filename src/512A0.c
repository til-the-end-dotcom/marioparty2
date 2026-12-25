/*
 * Board: the Bowser Suit, a second model that follows its wearer.
 *
 * Mario Party 3: src/overlays/ovl_80_shared_board/F9DE0.c.
 */
#include "common.h"
#include "game/board.h"
#include "types.h"
#include "game/gamework_data.h"
#include "game/effect.h"
#include "libfuncs.h"

extern omObjData *mbKSuitObj;
extern s16 mbKSuitMasuNo;
extern s32 mbKSuitMotionTbl[];
extern char *mbKSuitHeadObjTbl[];
extern u8 mbKSuitModelTbl[]; // model of the Koopa suit on each board
extern s32 *mbKSuitMotionTblTbl[]; // motion list of the Koopa suit on each board

void MBKSuitMain(omObjData *obj);

// Object function: keeps the suit on the player who wears it.
void MBKSuitMain(omObjData *obj) {
    GW_PLAYER *player = BoardPlayerGet(obj->work[0]);

    HuVecCopy3F(&mbKSuitModel->coords, &player->player_obj->coords);
    HuVecCopy3F(&mbKSuitModel->rot, &player->player_obj->rot);
    mbKSuitModel->velocity.x = player->player_obj->velocity.x;
}

const char mbHeadNodeStr_c005_000_bmerge1[] = "c005_000-bmerge1";
const char mbHeadNodeStr_Luigi1_atama_1[] = "Luigi1-atama_1";
const char mbHeadNodeStr_c003_000_head_1[] = "c003_000-head_1";
const char mbHeadNodeStr_C002_000b_bmerge10_1[] = "C002_000b-bmerge10_1";
const char mbHeadNodeStr_c001_000_atama_2[] = "c001_000-atama_2";
const char mbHeadNodeStr_atama_2[] = "atama_2";

// Make the suit for the current player. In Bowser's own turn (player 4) make the Bowser of this board.
Object *MBKSuitCreate(void) {
    u32 playerNo = GwSystem.current_player_index;
    GW_PLAYER *player = BoardPlayerGet(CUR_PLAYER);
    Object *model;
    omObjData *obj;

    MBKSuitKill();
    if (playerNo < 4) {
        mbKSuitModel = MBModelCreate(0x70, mbKSuitMotionTbl);
        obj = omAddObj(0x3FFF, 0, 0, -1, MBKSuitMain);
        mbKSuitObj = obj;
        obj->work[0] = playerNo;
        Hu3DModelObjLink(player->player_obj->omObj1->model[0], mbKSuitHeadObjTbl[gPlayers[playerNo].character], mbKSuitModel->omObj1->model[0], "21_kimoti_1b-atama_3");
        HuVecCopy3F(&mbKSuitModel->coords, &player->player_obj->coords);
    } else {
        model = MBModelCreate(mbKSuitModelTbl[GwSystem.current_board_index], mbKSuitMotionTblTbl[GwSystem.current_board_index]);
        mbKSuitModel = model;
        gPlayers[4].player_obj = model;
        MBModelDispOff(model);
    }
    return mbKSuitModel;
}

// Delete the Bowser Suit model and its follow object, if any.
void MBKSuitKill(void) {
    if (mbKSuitModel != NULL) {
        MBModelKill(mbKSuitModel);
        mbKSuitModel = NULL;
    }
    if (mbKSuitObj != NULL) {
        omDelObj(mbKSuitObj);
        mbKSuitObj = NULL;
    }
}

// Forgets the suit.
void MBKSuitInit(void) {
    mbKSuitModel = NULL;
    mbKSuitObj = NULL;
}

// Delete the suit when the board closes.
void MBKSuitClose(void) {
    MBKSuitKill();
}

// Set the suit model's motion.
void MBKSuitMotionSet(s16 motionNo, s32 attr) {
    MBMotionSet(mbKSuitModel, motionNo, attr);
}

// Blend the suit model into another motion.
void MBKSuitMotionShiftSet(s16 motionNo, s16 start, s16 blendTime, s32 attr) {
    MBMotionShiftSet(mbKSuitModel, motionNo, start, blendTime, attr);
}

// Puts Bowser where the guide of the star stands and gives him (player 4) the space chosen before.
void MBKSuitMasuPut(void) {
    HuVecCopy3F(&mbKSuitModel->coords, &mbStarGuideObj->coords);
    MBMasuLinkFind(mbKSuitMasuNo, &gPlayers[4].cur_chain_index, &gPlayers[4].cur_space_index);
    MBMasuLinkFind(mbKSuitMasuNo, &gPlayers[4].next_chain_index, &gPlayers[4].next_space_index);
    gPlayers[4].next_space_index++;
}

// Sets the space for MBKSuitMasuPut.
void MBKSuitMasuSet(s16 masuNo) {
    mbKSuitMasuNo = masuNo;
}

// Hides the suit.
void MBKSuitDispOff(void) {
    if (mbKSuitModel != NULL) {
        MBModelDispOff(mbKSuitModel);
    }
}

// Shows the suit.
void MBKSuitDispOn(void) {
    if (mbKSuitModel != NULL) {
        MBModelDispOn(mbKSuitModel);
    }
}
