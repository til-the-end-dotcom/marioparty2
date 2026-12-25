/*
 * Board: the status boxes of the four players with coins, stars, rank and items, the counting of
 * coins, and the displays of the Mini-Game Coaster (coasterStatus).
 *
 * Mario Party 3: src/overlays/ovl_80_shared_board/106A50.c.
 */
#include "common.h"
#include "game/board.h"
#include "enums.h"
#include "game/sprite.h"
#include "game/gamemes.h"
#include "game/coaster.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"
#include "game/mgno.h"

#define ABSF(x) (((x) > 0.0f) ? (x) : (0.0f - (x)))
#define ITEMS_POS_OFFSET_X 56
#define ITEMS_POS_OFFSET_Y 19

// Sprites of a status box.
enum {
    STATUS_SPR_BACK,
    STATUS_SPR_CHAR,
    STATUS_SPR_COIN,
    STATUS_SPR_ITEM = STATUS_SPR_COIN, // large picture of the item, while the box shows it
    STATUS_SPR_STAR,
    STATUS_SPR_COIN_NUM, // three digits
    STATUS_SPR_STAR_NUM = 7, // two digits
    STATUS_SPR_COM = 9,
    STATUS_SPR_RANK,
    STATUS_SPR_ITEM_ICON,
    STATUS_SPR_MAX
};

typedef struct MBStatusDigits {
    u8 digits[3];
    char unk_03[5];
    s16 counts[2];
} MBStatusDigits;

extern s32 mbStatusPairNo1;
extern s32 mbStatusPairNo2;
extern s16 mbVsSprGrp;
extern f32 mbStatusSprScale;
extern Vec2f mbVsSprPos;
extern s16 PlayerBoardStatusRootPosition[][2];
extern omObjData* mbCoinTakeObj[]; // counts the coins of a player up or down
extern Process* mbStatusProc;
extern s16 mbStatusSprResNo[];
extern s16 mbStatusTopSprRes;
extern s16 mbStatusTopSprGrp; // picture at the top of the screen in Horror Land
extern s16 mbVsSprResNo;
extern u8 mbStatusLayoutPosIdxTbl[];
extern s16 (*mbStatusDispPosTbl[])[2];
extern s16 mbStatusSprPosTbl[][2];
extern s32 mbStatusTopFileTbl[];
extern s32 mbStatusCharFileTbl[];
extern RGB mbStatusColorTbl[]; // color of a box for each kind of space: grey, blue, red and so on
extern f32 mbStatusMemberScaleTbl[]; // scale of each sprite of a status box

extern s16 mbStatusItemIconPos[2];
extern s16 mbStatusMemberPosTbl[][2]; // place of each sprite of a status box
extern s32 coasterStatusLifeFileTbl[];
extern s16 mbStatusIconSprRes[];
extern s16 mbStatusItemIconSprRes;
extern s16 coasterStatusLifeSprGrp;
extern s16 coasterStatusLifeSprRes;
extern s16 coasterStatusLifeNumSprGrp;
extern s16 coasterStatusLifeNumSprRes;
extern GAMEMES coasterStatusLifeStr;
extern Process *coasterStatusLifeProc;
extern s16 coasterStatusCoinNumSprGrp;
extern s16 coasterStatusCoinNumSprRes;
extern s16 coasterStatusCoinSprGrp;
extern s16 coasterStatusCoinSprRes;
extern GAMEMES coasterStatusCoinStr;
extern Process *coasterStatusCoinProc;
extern s16 coasterStatusWorldSprGrp;
extern s16 coasterStatusWorldSprRes;
extern GAMEMES coasterStatusWorldStr;
extern GAMEMES coasterStatusWorldDashStr;
extern Process *coasterStatusWorldProc;

void MBStatusNumUpdate(s32);
void MBStatusCharSprCreate(s32);
void MBStatusIconSprCreate(s32);
void MBStatusNumSprCreate(s32);
void MBStatusBackSprCreate(s32);
void MBStatusRankSprCreate(s32);
void MBStatusComSprCreate(s32);
void MBStatusItemIconSprCreate(s32);
void sMBStatusKill(s32 playerNo);
void MBStatusAnimKill(void);
void MBStatusItemDispSet(s32 playerNo, s32 dispF);
void sMBCoinTakeMain(omObjData *obj);
void MBStatusAnimCreate(void);
void MBStatusItemSprCreate(s32 playerNo);
void MBStatusMain(void);
void MBStatusTopSprCreate(void);
void sMBStatusCreate(s32 playerNo);
void sMBStatusPulseMain(omObjData *obj);
void MBStatusSprPosGet(s16 sprGrp, s16 memberNo, f32 *x, f32 *y);

// Redraw coin and star digits when they changed.
void MBStatusNumUpdate(s32 playerNo) {
    MBStatusDigits coinDigits;
    BoardStatus* status;
    s32 digitNum;
    s32 i;
    
    status = &mbStatusData[playerNo];
    coinDigits.digits[0] = gPlayers[playerNo].coins / 100;
    coinDigits.digits[1] = gPlayers[playerNo].coins / 10 % 10;
    coinDigits.digits[2] = gPlayers[playerNo].coins % 10;

    if (coinDigits.digits[0] == 0) {
        if (coinDigits.digits[1] == 0) {
            digitNum = 1;
        } else {
            digitNum = (coinDigits.digits[0] == 0) ? 2 : 3;
        }
    } else {
        digitNum = (coinDigits.digits[0] == 0) ? 2 : 3;
    }
    if (digitNum == 1) {
        SprAttrSet(status->spriteGroup, STATUS_SPR_COIN_NUM + 2, HUSPR_ATTR_DISPOFF);
        coinDigits.digits[1] = coinDigits.digits[2];
    } else {
        SprAttrReset(status->spriteGroup, STATUS_SPR_COIN_NUM + 2, HUSPR_ATTR_DISPOFF);
    }

    if (coinDigits.digits[0] == 0) {
        coinDigits.digits[0] = 10;
    }
    for (i = 0; i < 3; i++) {
        HuSprAnmSet(status->spriteGroup, STATUS_SPR_COIN_NUM + i, coinDigits.digits[i], 0);
        HuSprAnmModeSet(status->spriteGroup, STATUS_SPR_COIN_NUM + i, HUSPR_ANM_FRAMES);
    }

    if (gPlayers[playerNo].stars > 99) {
        HuSprAnmSet(status->spriteGroup, STATUS_SPR_STAR_NUM, 9, 0);
        HuSprAnmSet(status->spriteGroup, STATUS_SPR_STAR_NUM + 1, 9, 0);
    } else {
        if (gPlayers[playerNo].stars > 9) {
            HuSprAnmSet(status->spriteGroup, STATUS_SPR_STAR_NUM, (gPlayers[playerNo].stars / 10), 0);
        } else {
            HuSprAnmSet(status->spriteGroup, STATUS_SPR_STAR_NUM, 10, 0);
        }
        HuSprAnmSet(status->spriteGroup, STATUS_SPR_STAR_NUM + 1, gPlayers[playerNo].stars % 10, 0);
    }
    HuSprAnmModeSet(status->spriteGroup, STATUS_SPR_STAR_NUM, HUSPR_ANM_FRAMES);
    HuSprAnmModeSet(status->spriteGroup, STATUS_SPR_STAR_NUM + 1, HUSPR_ANM_FRAMES);

    coinDigits.counts[0] = gPlayers[playerNo].coins;
    coinDigits.counts[1] = gPlayers[playerNo].stars;
    for (i = 0; i < 2; i++) {
        if ((i != 0 && status->counts[i] != coinDigits.counts[i]) || (i == 0 && mbCoinTakeObj[playerNo] != NULL)) {
            if (status->popTimer[i] == 0) {
                HuSprAnmSpeedSet(status->spriteGroup, STATUS_SPR_COIN + i, 1.0f);
                status->popTimer[i] = 15;
            }
        }

        if (status->popTimer[i] != 0) {
            status->popTimer[i]--;
            if (status->popTimer[i] == 0) {
                if (i != 0 || mbCoinTakeObj[playerNo] == NULL) {
                    HuSprAnmSet(status->spriteGroup, STATUS_SPR_COIN + i, 0U, 0);
                    HuSprAnmSpeedSet(status->spriteGroup, STATUS_SPR_COIN + i, 0);
                    HuSprAnmModeSet(status->spriteGroup, STATUS_SPR_COIN + i, HUSPR_ANM_FRAMES);                       
                }
            }
        }
        status->counts[i] = coinDigits.counts[i];
    }
    if (status->rankOverride != -1) {
        HuSprAnmSet(status->spriteGroup, STATUS_SPR_RANK, status->rankOverride, 0);
    } else {
        s32 temp = MBPlayerRankGet(playerNo);
        HuSprAnmSet(status->spriteGroup, STATUS_SPR_RANK, temp, 0);
    }
    HuSprAnmModeSet(status->spriteGroup, STATUS_SPR_RANK, HUSPR_ANM_FRAMES);
    if (_CheckFlag(FLAG_STADIUM) != 0) {
        SprAttrSet(status->spriteGroup, STATUS_SPR_STAR_NUM, HUSPR_ATTR_DISPOFF);
        SprAttrSet(status->spriteGroup, STATUS_SPR_STAR_NUM + 1, HUSPR_ATTR_DISPOFF);
        SprAttrSet(status->spriteGroup, STATUS_SPR_STAR, HUSPR_ATTR_DISPOFF);
    }
}

// Hide every sprite of all four status boxes.
void MBStatusAllSprHide(void) {
    BoardStatus* sprite;
    s32 i, j;

    for (i = 0; i < 4; i++) {
        sprite = &mbStatusData[i];
        for (j = 0; j < STATUS_SPR_MAX; j++) {
            SprAttrSet(sprite->spriteGroup, j, HUSPR_ATTR_DISPOFF);
        }
    }
}

// Per-frame update of the boxes: visibility, numbers and rank.
void MBStatusMain(void) {
    s32 i, j;
    BoardStatus* sprite;

    while (1) {
        if (HmfPauseF == 0) {
            for (i = 0; i < 4; i++) {
                if (mbStatusPairNo1 != -1) {
                    if ((mbStatusPairNo2 != -1) && (i != mbStatusPairNo1) && (i != mbStatusPairNo2)) {
                        continue;
                    }
                }
                
                sprite = &mbStatusData[i];
                if (sprite->itemDispF == 0) {
                    if (sprite->uiVisible & 1) {
                        for (j = 0; j < STATUS_SPR_MAX; j++) {
                            SprAttrSet(sprite->spriteGroup, j, HUSPR_ATTR_DISPOFF);
                        }
                        continue;
                    } else {
                        for (j = 0; j < STATUS_SPR_MAX; j++) {
                            SprAttrReset(sprite->spriteGroup, j, HUSPR_ATTR_DISPOFF);
                        }
                        if ((gPlayers[i].flags & PLAYER_IS_CPU) && !(sprite->uiVisible & 1)) {
                            SprAttrReset(sprite->spriteGroup, STATUS_SPR_COM, HUSPR_ATTR_DISPOFF);
                        } else {
                            SprAttrSet(sprite->spriteGroup, STATUS_SPR_COM, HUSPR_ATTR_DISPOFF);
                        }

                        if ((gPlayers[i].item != -1) && !(sprite->uiVisible & 1)) {
                            SprAttrReset(sprite->spriteGroup, STATUS_SPR_ITEM_ICON, HUSPR_ATTR_DISPOFF);
                        } else {
                            SprAttrSet(sprite->spriteGroup, STATUS_SPR_ITEM_ICON, HUSPR_ATTR_DISPOFF);
                        }
                        MBStatusNumUpdate(i);
                    }
                } else {
                    if (sprite->uiVisible & 1) {
                        for (j = 0; j < 3; j++) {
                            SprAttrSet(sprite->spriteGroup, j, HUSPR_ATTR_DISPOFF);
                        }
                        SprAttrSet(sprite->spriteGroup, STATUS_SPR_COM, HUSPR_ATTR_DISPOFF);
                        continue;
                    } else {
                        for (j = 0; j < 2; j++) {
                            SprAttrReset(sprite->spriteGroup, j, HUSPR_ATTR_DISPOFF);
                        }
                        if (sprite->itemAnim[0] != -1) {
                            SprAttrReset(sprite->spriteGroup, j, HUSPR_ATTR_DISPOFF);
                        }
                        if ((gPlayers[i].flags) & PLAYER_IS_CPU && !(sprite->uiVisible & 1)) {
                            SprAttrReset(sprite->spriteGroup, STATUS_SPR_COM, HUSPR_ATTR_DISPOFF);
                        } else {
                            SprAttrSet(sprite->spriteGroup, STATUS_SPR_COM, HUSPR_ATTR_DISPOFF);
                        }
                    }
                }
                if (sprite->moveFrames > 0) {
                    sprite->moveFrames--;
                    sprite->xPos += sprite->speedX;
                    sprite->yPos += sprite->speedY;
                    sprite->speedX += sprite->accelX;
                    sprite->speedY += sprite->accelY;
                } else if (sprite->moveFrames == -1) {
                    sprite->moveFrames = -2;
                } else if (sprite->moveFrames != -2) {
                    sprite->xPos = sprite->targetX;
                    sprite->yPos = sprite->targetY;
                    sprite->moveFrames = -1;
                }
                SprPosSet(sprite->spriteGroup, STATUS_SPR_BACK, ((s32)(sprite->xPos + 0.5f) + ITEMS_POS_OFFSET_X), ((s32)(sprite->yPos + 0.5f) + ITEMS_POS_OFFSET_Y));     
            }
            if (mbVsSprGrp != -1) {
                mbStatusSprScale += 0.1f;
                if (mbStatusSprScale > 1.0f) {
                    mbStatusSprScale = 1.0f;
                }
                SprScaleSet(mbVsSprGrp, 0, mbStatusSprScale, mbStatusSprScale);
                if (mbStatusMoveTime > 0) {
                    mbStatusMoveTime--;
                    mbVsSprPos.x += mbVsSprVel.x;
                    mbVsSprPos.y += mbVsSprVel.y;
                    mbVsSprVel.x += mbStatusMoveAccel.x;
                    mbVsSprVel.y += mbStatusMoveAccel.y;
                    SprPosSet(mbVsSprGrp, 0, mbVsSprPos.x, mbVsSprPos.y);
                }
            }
        }
        HuPrcVSleep();
    }
}

// Add the character picture to a player's status box when the box is created.
void MBStatusCharSprCreate(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    s16 group = status->spriteGroup;

    SprAnimSet(group, STATUS_SPR_CHAR, mbStatusSprResNo[playerNo + 1], 0);
    HuSprAnmModeSet(group, STATUS_SPR_CHAR, HUSPR_ANM_FRAMES);
    SprPrioSet(group, STATUS_SPR_CHAR, playerNo * 5 + 0x4790);
    SprAttrSet(group, STATUS_SPR_CHAR, HUSPR_ATTR_XLU);
    SprPosSet(group, STATUS_SPR_CHAR, mbStatusSprPosTbl[STATUS_SPR_CHAR][0], mbStatusSprPosTbl[STATUS_SPR_CHAR][1]);
    status->unk_05 = 0;
}

// Adds the coin and the star to a player's status box.
void MBStatusIconSprCreate(s32 playerNo) {
    s16 group = mbStatusData[playerNo].spriteGroup;
    s32 i;

    for (i = 0; i < 2; i++) {
        SprAnimSet(group, STATUS_SPR_COIN + i, mbStatusIconSprRes[i], 0);
        SprPrioSet(group, STATUS_SPR_COIN + i, playerNo * 5 + 0x4790);
        SprAttrSet(group, STATUS_SPR_COIN + i, HUSPR_ATTR_XLU);
        SprRotSet(group, STATUS_SPR_COIN + i, 0.0f);
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            SprPosSet(group, STATUS_SPR_COIN + i, mbStatusSprPosTbl[STATUS_SPR_COIN + i][0], mbStatusSprPosTbl[STATUS_SPR_COIN + i][1]);
        } else {
            SprPosSet(group, STATUS_SPR_COIN + i, mbStatusMemberPosTbl[STATUS_SPR_COIN + i][0], mbStatusMemberPosTbl[STATUS_SPR_COIN + i][1]);
        }
        HuSprAnmSpeedSet(group, STATUS_SPR_COIN + i, 0.0f);
        HuSprAlphaSet(group, STATUS_SPR_COIN + i, 0x100);
    }
}

// Add the five digit sprites to a player's status box and mark both counts to be redrawn.
void MBStatusNumSprCreate(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    void *data;
    s16 group;
    s32 i;

    data = DataRead(0xA016B);
    status->numAnim = SprAnimRead(data);
    group = status->spriteGroup;
    for (i = 0; i < 5; i++) {
        SprAnimSet(group, STATUS_SPR_COIN_NUM + i, status->numAnim, 0);
        HuSprAnmModeSet(group, STATUS_SPR_COIN_NUM + i, HUSPR_ANM_FRAMES);
        HuSprAnmSet(group, STATUS_SPR_COIN_NUM + i, 10, 0);
        SprPrioSet(group, STATUS_SPR_COIN_NUM + i, playerNo * 5 + 0x4790);
        SprAttrSet(group, STATUS_SPR_COIN_NUM + i, HUSPR_ATTR_XLU);
        if (_CheckFlag(FLAG_STADIUM) == 0) {
            SprPosSet(group, STATUS_SPR_COIN_NUM + i, mbStatusSprPosTbl[STATUS_SPR_COIN_NUM + i][0], mbStatusSprPosTbl[STATUS_SPR_COIN_NUM + i][1]);
        } else {
            SprPosSet(group, STATUS_SPR_COIN_NUM + i, mbStatusMemberPosTbl[STATUS_SPR_COIN_NUM + i][0], mbStatusMemberPosTbl[STATUS_SPR_COIN_NUM + i][1]);
        }
        HuSprColorSet(group, STATUS_SPR_COIN_NUM + i, 0xFF, 0xFF, 0xFF);
    }
    DataClose(data);
}

// Create a status box's sprite group and add its background.
void MBStatusBackSprCreate(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    s16 sprGrp = SprCreate(STATUS_SPR_MAX, 5);

    status->spriteGroup = sprGrp;
    SprAnimSet(sprGrp, STATUS_SPR_BACK, mbStatusSprResNo[0], 0);
    SprPrioSet(sprGrp, STATUS_SPR_BACK, ((playerNo * 5) + 0x4790));
    SprAttrSet(sprGrp, STATUS_SPR_BACK, HUSPR_ATTR_XLU);
    SprPosSet(sprGrp, STATUS_SPR_BACK, 0, 0);
}

// Add the rank sprite to a status box and mark it to be redrawn.
void MBStatusRankSprCreate(s32 playerNo) {
    s16 group = mbStatusData[playerNo].spriteGroup;

    SprAnimSet(group, STATUS_SPR_RANK, mbStatusSprResNo[8], 0);
    HuSprAnmModeSet(group, STATUS_SPR_RANK, HUSPR_ANM_FRAMES);
    HuSprAnmSet(group, STATUS_SPR_RANK, 0, 0);
    SprPrioSet(group, STATUS_SPR_RANK, playerNo * 5 + 0x478F);
    SprAttrSet(group, STATUS_SPR_RANK, HUSPR_ATTR_XLU);
    SprPosSet(group, STATUS_SPR_RANK, mbStatusSprPosTbl[STATUS_SPR_RANK][0], mbStatusSprPosTbl[STATUS_SPR_RANK][1]);
}

// Add the computer player mark to a status box; hidden for a human.
void MBStatusComSprCreate(s32 playerNo) {
    s16 group = mbStatusData[playerNo].spriteGroup;

    SprAnimSet(group, STATUS_SPR_COM, mbStatusSprResNo[9], 0);
    HuSprAnmModeSet(group, STATUS_SPR_COM, HUSPR_ANM_FRAMES);
    SprPrioSet(group, STATUS_SPR_COM, playerNo * 5 + 0x478E);
    SprAttrSet(group, STATUS_SPR_COM, HUSPR_ATTR_XLU);
    SprPosSet(group, STATUS_SPR_COM, mbStatusSprPosTbl[STATUS_SPR_COM][0], mbStatusSprPosTbl[STATUS_SPR_COM][1]);
    if (!(gPlayers[playerNo].flags & PLAYER_IS_CPU)) {
        SprAttrSet(group, STATUS_SPR_COM, HUSPR_ATTR_DISPOFF);
    }
}

// Adds the small picture of the player's item to a status box. It is hidden without an item.
void MBStatusItemIconSprCreate(s32 playerNo) {
    s16 group = mbStatusData[playerNo].spriteGroup;

    SprAnimSet(group, STATUS_SPR_ITEM_ICON, mbStatusItemIconSprRes, 0);
    HuSprAnmModeSet(group, STATUS_SPR_ITEM_ICON, HUSPR_ANM_FRAMES);
    SprPrioSet(group, STATUS_SPR_ITEM_ICON, playerNo * 5 + 0x478E);
    SprAttrSet(group, STATUS_SPR_ITEM_ICON, HUSPR_ATTR_XLU);
    SprPosSet(group, STATUS_SPR_ITEM_ICON, mbStatusItemIconPos[0], mbStatusItemIconPos[1]);
    if (gPlayers[playerNo].item == -1) {
        SprAttrSet(group, STATUS_SPR_ITEM_ICON, HUSPR_ATTR_DISPOFF);
    }
}

// Horror Land: shows the picture at the top of the screen that belongs to the first value of the board data.
void MBStatusTopSprCreate(void) {
    void *data;

    if (mbStatusTopSprGrp == -1) {
        mbStatusTopSprGrp = SprCreate(1, 5);
    }
    data = DataRead(mbStatusTopFileTbl[mbBoardData.data[0]]);
    if (mbStatusTopSprRes == -1) {
        mbStatusTopSprRes = SprAnimRead(data);
    }
    DataClose(data);
    SprAnimSet(mbStatusTopSprGrp, 0, mbStatusTopSprRes, 0);
    HuSprAnmModeSet(mbStatusTopSprGrp, 0, HUSPR_ANM_FRAMES);
    SprPrioSet(mbStatusTopSprGrp, 0, 0x4790);
    SprAttrSet(mbStatusTopSprGrp, 0, HUSPR_ATTR_XLU);
    SprPosSet(mbStatusTopSprGrp, 0, 0xA0, 0x24);
}

// Removes the picture at the top of the screen.
void MBStatusTopSprKill(void) {
    if (mbStatusTopSprRes != -1) {
        SprAnimKill(mbStatusTopSprRes);
        mbStatusTopSprRes = -1;
    }
    if (mbStatusTopSprGrp != -1) {
        SprKill(mbStatusTopSprGrp);
        mbStatusTopSprGrp = -1;
    }
}

// Read the pictures that the status boxes share: the box, the characters, coin and star, rank, COM and items.
void MBStatusAnimCreate(void) {
    void *data;
    s32 i;
    s16 *anims;
    s32 files[2] = { 0xA0172, 0xA0171 };

    anims = mbStatusSprResNo;
    data = DataRead(0xA0166);
    anims[0] = SprAnimRead(data);
    DataClose(data);

    // one sprite per player
    for (i = 0; i < 4; i++) {
        data = DataRead(mbStatusCharFileTbl[gPlayers[i].character]);
        anims[i + 1] = SprAnimRead(data);
        DataClose(data);
    }

    // coin and star
    for (i = 0; i < ARRAY_COUNT(files); i++) {
        data = DataRead(files[i]);
        anims[i + 5] = SprAnimRead(data);
        DataClose(data);
    }

    // rank
    data = DataRead(0xA0168);
    anims[8] = SprAnimRead(data);
    DataClose(data);

    // COM text
    data = DataRead(0xA0169);
    anims[9] = SprAnimRead(data);
    DataClose(data);

    data = DataRead(0xA016A);
    anims[10] = SprAnimRead(data);
    DataClose(data);
}

// Free the pictures shared by the status boxes when the boxes are removed.
void MBStatusAnimKill(void) {
    s32 i;
    s16 *anims = mbStatusSprResNo;

    SprAnimKill(anims[0]);
    for (i = 0; i < 4; i++) {
        SprAnimKill(anims[i + 1]);
    }
    for (i = 0; i < 2; i++) {
        SprAnimKill(anims[i + 5]);
    }
    SprAnimKill(anims[8]);
    SprAnimKill(anims[9]);
    SprAnimKill(anims[10]);
}

// Create one player's status box with all its sprites.
void sMBStatusCreate(s32 playerNo) {
    BoardStatus* sprite;
    s32 i;

    sprite = &mbStatusData[playerNo];
    for (i = 0; i < 2; i++) {
        sprite->popTimer[i] = 0;
    }

    sprite->counts[0] = gPlayers[playerNo].coins;
    sprite->counts[1] = gPlayers[playerNo].stars;
    sprite->uiVisible = 0;
    sprite->rankOverride = -1;
    sprite->itemDispF = 0;
    MBStatusBackSprCreate(playerNo);
    MBStatusColorSet(playerNo, 0);
    MBStatusPosSet(playerNo, PlayerBoardStatusRootPosition[playerNo][0], PlayerBoardStatusRootPosition[playerNo][1]);
    MBStatusCharSprCreate(playerNo);
    MBStatusIconSprCreate(playerNo);
    MBStatusNumSprCreate(playerNo);
    MBStatusRankSprCreate(playerNo);
    MBStatusComSprCreate(playerNo);
    MBStatusItemIconSprCreate(playerNo);
    MBStatusNumUpdate(playerNo);
    mbCoinTakeObj[playerNo] = NULL;
    sprite->pulseObj = NULL;
}

// Create the boxes for all four players.
void MBStatusInit(void) {
    s32 i;

    MBStatusAnimCreate();
    for (i = 0; i < 4; i++) {
        sMBStatusCreate(i);
    }
    mbStatusProc = omAddPrcObj(MBStatusMain, 0, 0x2000, 0);
    omPrcSetStatBit(mbStatusProc, OM_STAT_NO_ALL_PAUSE);
    mbVsSprResNo = -1;
    mbVsSprGrp = -1;
    mbStatusPairNo1 = -1;
    mbStatusPairNo2 = -1;
    if (GwSystem.current_board_index == 2 && MBOvlReturnCheck() == 0 && _CheckFlag(FLAG_BOARD_GAME) != 0) {
        MBStatusTopSprCreate();
    }
}

// Remove one player's status box, its pictures and any running effect objects.
void sMBStatusKill(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];

    switch (status->itemDispF) {
        case 0:
            SprAnimKill(status->numAnim);
            break;
        case 1:
            if (status->itemAnim[0] != -1) {
                SprAnimKill(status->itemAnim[0]);
            }
            break;
    }
    SprKill(status->spriteGroup);
    if (status->pulseObj != NULL) {
        omDelObj(status->pulseObj);
        status->pulseObj = NULL;
    }
    if (mbCoinTakeObj[playerNo] != NULL) {
        omDelObj(mbCoinTakeObj[playerNo]);
        mbCoinTakeObj[playerNo] = NULL;
    }
}

// Remove all status boxes and the VS picture.
void MBStatusClose(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        sMBStatusKill(i);
    }
    MBStatusAnimKill();
    HuPrcKill(mbStatusProc);
    MBVsSprKill();
    mbStatusPairNo1 = -1;
    mbStatusPairNo2 = -1;
    if (GwSystem.current_board_index == 2 && MBOvlReturnCheck() == 0) {
        MBStatusTopSprKill();
    }
}

// Tint a box and remember the color as the player's space type.
void MBStatusColorSet(u32 playerNo, s32 spaceType) {
    if (playerNo < 4) {
        HuSprColorSet(mbStatusData[playerNo].spriteGroup, STATUS_SPR_BACK, mbStatusColorTbl[spaceType].r, mbStatusColorTbl[spaceType].g, mbStatusColorTbl[spaceType].b);
        mbStatusData[playerNo].spaceType = spaceType;
    }
}

// Return the color last set on a player's status box.
s32 MBStatusColorGet(s32 playerNo) {
    return mbStatusData[playerNo].spaceType;
}

// Store a rank to override the one a status box shows.
void MBStatusRankSet(s32 playerNo, s32 value) {
    mbStatusData[playerNo].rankOverride = value;
}

// Put a player's status box at a screen position and stop any move.
void MBStatusPosSet(s32 playerIndex, s16 x, s16 y) {
    BoardStatus *boardStatus;

    boardStatus = &mbStatusData[playerIndex];
    boardStatus->targetX = x;
    boardStatus->xPos = x;
    boardStatus->targetY = y;
    boardStatus->yPos = y;
    boardStatus->speedX = boardStatus->speedY = 0;
    boardStatus->moveFrames = -2;
    SprPosSet(boardStatus->spriteGroup, 0, x + ITEMS_POS_OFFSET_X, y + ITEMS_POS_OFFSET_Y);
}

// Put a player's status box in its place in the given layout. Used to show the turn order.
void MBStatusDispSideSet(s32 playerNo, s32 layout) {
    s32 index = (layout * 4) + playerNo;
    MBStatusPosSet(playerNo, PlayerBoardStatusRootPosition[index][0], PlayerBoardStatusRootPosition[index][1]);
}

// Put a player's status box at one of the eight standard positions.
void MBStatusSideSet(s32 playerNo, s32 posNo) {
    MBStatusPosSet(playerNo, PlayerBoardStatusRootPosition[posNo][0], PlayerBoardStatusRootPosition[posNo][1]);
}

// GOTO-REVIEW: two groups of cases set another time and then share the block of a third group. Falls through for one of them. Tried: the block
// written out for the other one, which the compiler does not merge.
s32 MBStatusDispMoveSet(s32 mode) {
    u8 slot[8];
    u8 group1[8];
    u8 group2[8];
    BoardStatus *status;
    s32 i;
    u8 group1Count;
    u8 group2Count;
    u8 otherCount;

    group1Count = 0;
    group2Count = 0;

    // Mode 2 puts the boxes together by team: blue on one side, red on the other.
    if (mode == 2) {
        otherCount = 0;
        group1Count = 0;
        for (i = 0; i < 4; i++) {
            switch (mbStatusData[i].spaceType) {
            case SPACE_BLUE:
                group1[group1Count++] = i;
                break;
            case SPACE_RED:
                group2[group2Count++] = i;
                break;
            default:
                otherCount++;
                break;
            }
        }

        // Somebody has neither color yet: all in one row.
        if (otherCount != 0) {
            for (i = 0; i < 5; i++) {
                group1[i] = i;
            }
            group1Count = 5;
            group2Count = 0;
        }
        otherCount = 0;
        for (i = 0; i < group1Count; i++) {
            slot[group1[i]] = otherCount++;
        }
        for (i = 0; i < group2Count; i++) {
            slot[group2[i]] = otherCount++;
        }
    }

    for (i = 0; i < 4; i++) {
        status = &mbStatusData[i];

        /* Modes 10-13, 14-17 and 18-21 target one specific player only. */
        if ((mode >= 10) && (mode <= 13) && (i != mode - 10)) continue;
        if ((mode >= 14) && (mode <= 17) && (i != mode - 14)) continue;
        if ((mode >= 18) && (mode <= 21) && (i != mode - 18)) continue;
        // Modes 22 to 24 move the two players of a pair.
        if ((mode == 22) && (i != mbStatusPairNo1)) continue;
        if ((mode == 23) && (i != mbStatusPairNo2)) continue;
        if ((mode == 24) && (i != mbStatusPairNo2)) continue;

        switch (mode) {
        case 0:
        case 10:
        case 11:
        case 12:
        case 13:
            MBStatusPosSet(i, PlayerBoardStatusRootPosition[i + 4][0],
                              PlayerBoardStatusRootPosition[i + 4][1]);
            break;
        case 22:
            MBStatusPosSet(mbStatusPairNo1,
                           PlayerBoardStatusRootPosition[4][0],
                           PlayerBoardStatusRootPosition[4][1]);
            break;
        case 23:
            MBStatusPosSet(mbStatusPairNo2,
                           PlayerBoardStatusRootPosition[7][0],
                           PlayerBoardStatusRootPosition[7][1]);
            break;
        case 24:
            MBStatusPosSet(mbStatusPairNo2,
                           PlayerBoardStatusRootPosition[5][0],
                           PlayerBoardStatusRootPosition[5][1]);
            break;
        }

        status->moveFrames = 19;
        switch (mode) {
        case 25:
        case 26:
            status->moveFrames = 5;
            goto dummy;
        case 6:
        case 7:
        case 8:
        case 9:
            status->moveFrames = 15;
            /* fallthrough */
        case 0:
        case 1:
        case 3:
        case 4:
        case 10:
        case 11:
        case 12:
        case 13:
            dummy:
            status->targetX = PlayerBoardStatusRootPosition[mbStatusLayoutPosIdxTbl[mode] + i][0];
            status->targetY = PlayerBoardStatusRootPosition[mbStatusLayoutPosIdxTbl[mode] + i][1];
            break;
        case 2:
            status->targetX = mbStatusDispPosTbl[group1Count][slot[i]][0];
            status->targetY = mbStatusDispPosTbl[group1Count][slot[i]][1];
            status->moveFrames = 9;
            break;
        case 5:
            /* Slide off whichever side of the screen it is already on. */
            if (status->xPos >= 160.0f) {
                status->targetX = status->xPos + 1920.0f;
            } else {
                status->targetX = status->xPos - 1920.0f;
            }
            status->targetY = status->yPos;
            status->moveFrames = 19;
            break;
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
            status->targetX = PlayerBoardStatusRootPosition[mbStatusLayoutPosIdxTbl[mode] + i][0];
            status->targetY = status->yPos;
            break;
        case 22:
            status->targetX = PlayerBoardStatusRootPosition[0][0];
            status->targetY = PlayerBoardStatusRootPosition[0][1];
            break;
        case 23:
            status->targetX = PlayerBoardStatusRootPosition[3][0];
            status->targetY = PlayerBoardStatusRootPosition[3][1];
            break;
        case 24:
            status->targetX = PlayerBoardStatusRootPosition[1][0];
            status->targetY = PlayerBoardStatusRootPosition[1][1];
            break;
        }

        // The speed grows evenly, so that the box is at its target after moveFrames frames.
        status->speedX = status->accelX = (2.0f * (status->targetX - status->xPos)) / (f32) ((status->moveFrames + 1) * (status->moveFrames + 1));
        status->speedY = status->accelY = (2.0f * (status->targetY - status->yPos)) / (f32) ((status->moveFrames + 1) * (status->moveFrames + 1));

        if (mode == 5) {
            mbVsSprVel.x = mbStatusMoveAccel.x = 0.0f;
            mbVsSprVel.y = mbStatusMoveAccel.y = 2.0f;
            mbStatusMoveTime = status->moveFrames;
        }
    }

    // Write down the teams for the minigame. The single player of one against three is always team 0.
    if ((mode == 2) && (group1Count != 5)) {
        if ((group1Count == 4) || (group1Count == 0)) {
            /* Free-for-all: everyone in their own group. */
            for (i = 0; i < 4; i++) {
                gPlayers[i].group = i;
            }
        } else if (group1Count == 3) {
            for (i = 0; i < group1Count; i++) {
                gPlayers[group1[i]].group = 1;
            }
            for (i = 0; i < group2Count; i++) {
                gPlayers[group2[i]].group = 0;
            }
        } else {
            for (i = 0; i < group1Count; i++) {
                gPlayers[group1[i]].group = 0;
            }
            for (i = 0; i < group2Count; i++) {
                gPlayers[group2[i]].group = 1;
            }
        }
    }

    if ((mode == 6) || (mode == 7) || (mode == 8) || (mode == 9)) {
        for (i = 0; i < 4; i++) {
            if (i == mode - 6) {
                gPlayers[i].group = 0;
            } else {
                gPlayers[i].group = 1;
            }
        }
    }

    return 0;
}

// TRUE while any box is still moving.
s32 MBStatusMoveCheck(void) {
    s32 moving = FALSE;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (mbStatusData[i].moveFrames != -2) {
            moving = TRUE;
        }
    }
    return moving;
}

// Work out the minigame type from the box colors, or -1 if a box is neither blue nor red.
s32 MBStatusMgTypeGet(void) {
    u8 bluePlayers[4];
    u8 redPlayers[4];
    u8 otherCount = 0;
    u8 redCount = 0;
    u8 blueCount = 0;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        switch (mbStatusData[i].spaceType) {
            case SPACE_BLUE:
                bluePlayers[blueCount++] = i;
                break;
            case SPACE_RED:
                redPlayers[redCount++] = i;
                break;
            default:
                otherCount++;
        }
    }

    if (otherCount > 0) {
        return -1;
    }

    if (blueCount == 0 || blueCount == 4) {
        return MG_TYPE_4P;
    }

    if (blueCount == 1) {
        mbStatusMgSoloPlayerNo = bluePlayers[0];
        return MG_TYPE_1VS3;
    }

    if (blueCount == 3) {
        mbStatusMgSoloPlayerNo = redPlayers[0];
        return MG_TYPE_1VS3;
    }

    return MG_TYPE_2VS2;
}

// Create the VS picture, at size 0, unless it already exists.
void MBVsSprCreate(void) {
    void *data;

    if (mbVsSprGrp == -1) {
        mbVsSprGrp = SprCreate(1, 5);
        data = DataRead(0xA0160);
        mbVsSprPos.y = 158.0f;
        mbVsSprResNo = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(mbVsSprGrp, 0, mbVsSprResNo, 0);
        SprPrioSet(mbVsSprGrp, 0, 0x4780);
        SprAttrSet(mbVsSprGrp, 0, HUSPR_ATTR_XLU);
        SprPosSet(mbVsSprGrp, 0, 0xA0, mbVsSprPos.y);
        SprScaleSet(mbVsSprGrp, 0, 0.0f, 0.0f);
        mbStatusSprScale = 0.0f;
        mbVsSprPos.x = 160.0f;
        mbVsSprVel.x = mbVsSprVel.y = 0.0f;
        mbStatusMoveTime = 0;
    }
}

// Creates the VS picture at height y. It is created in the middle; x counts once it moves.
void MBVsSprCreateY(f32 x, f32 y) {
    void *data;

    if (mbVsSprGrp == -1) {
        mbVsSprGrp = SprCreate(1, 5);
        data = DataRead(0xA0160);
        mbVsSprPos.y = y;
        mbVsSprResNo = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(mbVsSprGrp, 0, mbVsSprResNo, 0);
        SprPrioSet(mbVsSprGrp, 0, 0x4780);
        SprAttrSet(mbVsSprGrp, 0, HUSPR_ATTR_XLU);
        SprPosSet(mbVsSprGrp, 0, 0xA0, mbVsSprPos.y);
        SprScaleSet(mbVsSprGrp, 0, 0.0f, 0.0f);
        mbStatusSprScale = 0.0f;
        mbVsSprPos.x = x;
        mbVsSprVel.x = mbVsSprVel.y = 0.0f;
        mbStatusMoveTime = 0;
    }
}

// Remove the VS picture if it exists.
void MBVsSprKill(void) {
    if (mbVsSprGrp != -1) {
        SprKill(mbVsSprGrp);
        mbVsSprGrp = -1;
    }
    if (mbVsSprResNo != -1) {
        SprAnimKill(mbVsSprResNo);
        mbVsSprResNo = -1;
    }
}

// Grow and shrink a box in a loop.
void sMBStatusPulseMain(omObjData *obj) {
    BoardStatus *status = &mbStatusData[obj->work[0]];
    f32 xScale;
    f32 yScale;
    s32 i;

    for (i = 0; i < STATUS_SPR_MAX; i++) {
        xScale = ABSF(sindf(obj->rot.x) * 0.15f) + mbStatusMemberScaleTbl[i];
        yScale = ABSF(sindf(obj->rot.x) * 0.15f) + mbStatusMemberScaleTbl[i];
        SprScaleSet(status->spriteGroup, i, xScale, yScale);
    }
    obj->rot.x += 10.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
}

// Start a box pulsing (and reset the size of all boxes).
void MBStatusPulseStart(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    omObjData *obj;
    s32 i;
    s32 j;

    if (status->pulseObj == NULL) {
        obj = omAddObj(-0x8000, 0, 0, -1, sMBStatusPulseMain);
        status->pulseObj = obj;
        obj->rot.x = 0.0f;
        obj->work[0] = playerNo;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < STATUS_SPR_MAX; j++) {
                SprScaleSet(mbStatusData[i].spriteGroup, j, mbStatusMemberScaleTbl[j], mbStatusMemberScaleTbl[j]);
            }
        }
    }
}

// Stop a box pulsing.
void MBStatusPulseStop(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    s32 i;

    if (status->pulseObj != NULL) {
        omDelObj(status->pulseObj);
        status->pulseObj = NULL;
        for (i = 0; i < STATUS_SPR_MAX; i++) {
            SprScaleSet(status->spriteGroup, i, mbStatusMemberScaleTbl[i], mbStatusMemberScaleTbl[i]);
        }
    }
}

// Move coins to or from the player one at a time, with sounds.
void sMBCoinTakeMain(omObjData *obj) {
    s32 played = 0;

    while (obj->scale.y <= 0.0f) {
        if (obj->trans.x > 0.0f) {
            MBPlayerCoinAdd(obj->work[0], 1);
            if (obj->work[3] != 0 && played == 0 && obj->scale.z >= 3.0f) {
                HuAudFXPlay(0x32B);
                played = 1;
                obj->scale.z -= 3.0f;
            }
            obj->trans.x -= 1.0f;

        } else {
            MBPlayerCoinAdd(obj->work[0], -1);
            obj->trans.x += 1.0f;
            if (obj->work[3] != 0) {
                if ((played == 0) && (obj->scale.z >= 3.0f)) {
                    HuAudFXPlay(0x33C);
                    played = 1;
                    obj->scale.z -= 3.0f;
                }
                if ((obj->trans.x == 0.0f) || (gPlayers[obj->work[0]].coins == 0)) {
                    HuAudFXPlay(0x33D);
                }
            }
        }

        if ((obj->trans.x == 0.0f) || (gPlayers[obj->work[0]].coins == 0)) {
            mbCoinTakeObj[obj->work[0]] = NULL;
            omDelObj(obj);
            return;
        }
        obj->scale.y += obj->scale.x;
    }

    obj->scale.y -= 1.0f;
    obj->scale.z += 2.0f;
}

// Count a player's coins up or down on the status box; soundF picks whether it makes sound. If a count is already running, the coins are added at once.
void MBCoinTakeCreateSound(s32 playerIndex, s32 coinAmount, s32 soundF) {
    if (coinAmount != 0) {
        if (mbCoinTakeObj[playerIndex] != NULL) {
            MBPlayerCoinAdd(playerIndex, coinAmount);
            return;
        }

        if ((gPlayers[playerIndex].coins == 0) && (coinAmount < 0)) {
            return;
        }

        mbCoinTakeObj[playerIndex] = omAddObj(-0x8000, 0, 0, -1, sMBCoinTakeMain);
        mbCoinTakeObj[playerIndex]->work[0] = playerIndex;
        mbCoinTakeObj[playerIndex]->trans.x = coinAmount;

        mbCoinTakeObj[playerIndex]->scale.x = coinAmount > 0.0f ? (30.0f / coinAmount) : (30.0f / (0.0f - coinAmount));

        mbCoinTakeObj[playerIndex]->scale.y = 0.0f;
        mbCoinTakeObj[playerIndex]->scale.z = 3.0f;
        mbCoinTakeObj[playerIndex]->work[3] = soundF;
    }
}

// Give or take coins with the counting effect and sound.
void MBCoinTakeCreate(s32 playerNo, s32 coinAmount) {
    MBCoinTakeCreateSound(playerNo, coinAmount, 1);
}

// Return TRUE while a player's coin count effect is running.
s32 MBCoinTakeCheck(s32 playerNo) {
    if (mbCoinTakeObj[playerNo]) {
        return TRUE;
    } else {
        return FALSE;
    }
}

// Clears a field of the status box that nothing reads. The name is a guess from the calls in Chance Time.
void MBCoinTakeStop(s32 playerNo) {
    mbStatusData[playerNo].unk_05 = 0;
}

// Return TRUE unless the status boxes are hidden. The pause menu uses it to restore them.
s32 MBStatusHideCheck(void) {
    if (mbStatusData->uiVisible & 1) {
        return FALSE;
    } else {
        return TRUE;
    }
}

// Hides all status boxes.
void MBStatusHideAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        mbStatusData[i].uiVisible |= 1;
    }
    if (mbStatusTopSprGrp != -1) {
        SprAttrSet(mbStatusTopSprGrp, 0, HUSPR_ATTR_DISPOFF);
    }
}

// Shows the status boxes again.
void MBStatusShowAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        mbStatusData[i].uiVisible &= ~1;
    }
    if (mbStatusTopSprGrp != -1) {
        SprAttrReset(mbStatusTopSprGrp, 0, HUSPR_ATTR_DISPOFF);
    }
}

// Set the player that status box moves 23 and 24 act on (-1 for none). The Koopa scene uses it.
void MBStatusDuelRivalSet(s32 playerNo) {
    mbStatusPairNo2 = playerNo;
}

// Create the boxes in the second layout, keeping each player's color.
void MBStatusDuelMapInit(void) {
    s32 i;

    MBStatusAnimCreate();
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        sMBStatusCreate(i);
        MBStatusPosSet(i, PlayerBoardStatusRootPosition[i + 4][0], PlayerBoardStatusRootPosition[i + 4][1]);
        MBStatusColorSet(i, gPlayers[i].player_space_color);
    }
    mbStatusProc = omAddPrcObj(MBStatusMain, 0, 0x2000, 0);
    omPrcSetStatBit(mbStatusProc, OM_STAT_NO_ALL_PAUSE);
    mbVsSprResNo = -1;
    mbVsSprGrp = -1;
}

// Remove the two boxes set below.
void MBStatusDuelClose(void) {
    sMBStatusKill(mbStatusPairNo1);
    sMBStatusKill(mbStatusPairNo2);
    MBStatusAnimKill();
    HuPrcKill(mbStatusProc);
    MBVsSprKill();
    mbStatusPairNo1 = -1;
    mbStatusPairNo2 = -1;
}

// Set the two players of the Chance Time trade, used by moves 22 and 23.
void MBStatusDuelPlayerSet(s32 playerNo1, s32 playerNo2) {
    mbStatusPairNo1 = playerNo1;
    mbStatusPairNo2 = playerNo2;
}

// Start status box move 22, which moves the first player of the Chance Time trade.
void MBStatusTradeFirstMove(void) {
    MBStatusDispMoveSet(22);
}

// Start status box move 23, which moves the second player of the Chance Time trade.
void MBStatusTradeSecondMove(void) {
    MBStatusDispMoveSet(23);
}

// Process: shows the world and the minigame at the top of the Mini-Game Coaster.
void coasterStatus_WorldProc(void) {
    s32 i;

    while (TRUE) {
        if (coasterMgIndex == -1 || coasterMgLevel == -1) {
            SprAttrSet(coasterStatusWorldSprGrp, 0, HUSPR_ATTR_DISPOFF);
            SprAttrSet(coasterStatusWorldSprGrp, 1, HUSPR_ATTR_DISPOFF);
            for (i = 0; i < 5; i++) {
                SprAttrSet(coasterStatusWorldStr.strGId[0], i + 1, HUSPR_ATTR_DISPOFF);
            }
            SprAttrSet(coasterStatusWorldDashStr.strGId[0], 1, HUSPR_ATTR_DISPOFF);
        } else {
            SprAttrReset(coasterStatusWorldSprGrp, 0, HUSPR_ATTR_DISPOFF);
            SprAttrReset(coasterStatusWorldSprGrp, 1, HUSPR_ATTR_DISPOFF);
            for (i = 0; i < 5; i++) {
                SprAttrReset(coasterStatusWorldStr.strGId[0], i + 1, HUSPR_ATTR_DISPOFF);
            }
            SprAttrReset(coasterStatusWorldDashStr.strGId[0], 1, HUSPR_ATTR_DISPOFF);
            HuSprAnmModeSet(coasterStatusWorldSprGrp, 0, HUSPR_ANM_FRAMES);
            HuSprAnmSet(coasterStatusWorldSprGrp, 0, coasterMgIndex, 0);
            HuSprAnmModeSet(coasterStatusWorldSprGrp, 1, HUSPR_ANM_FRAMES);
            HuSprAnmSet(coasterStatusWorldSprGrp, 1, coasterMgLevel, 0);
        }
        HuPrcVSleep();
    }
}

// Process: shows the lives of the Mini-Game Coaster.
void coasterStatus_LifeProc(void) {
    s32 value;

    while (TRUE) {
        value = coasterWork.lives;
        if (value < 0) {
            value = 0;
        }
        if (value >= 100) {
            value = 99;
        }
        if (value >= 10) {
            HuSprAnmModeSet(coasterStatusLifeNumSprGrp, 0, HUSPR_ANM_FRAMES);
            HuSprAnmSet(coasterStatusLifeNumSprGrp, 0, value / 10, 0);
            SprAttrReset(coasterStatusLifeNumSprGrp, 1, HUSPR_ATTR_DISPOFF);
        } else {
            HuSprAnmModeSet(coasterStatusLifeNumSprGrp, 0, HUSPR_ANM_FRAMES);
            HuSprAnmSet(coasterStatusLifeNumSprGrp, 0, value % 10, 0);
            SprAttrSet(coasterStatusLifeNumSprGrp, 1, HUSPR_ATTR_DISPOFF);
        }
        HuSprAnmModeSet(coasterStatusLifeNumSprGrp, 1, HUSPR_ANM_FRAMES);
        HuSprAnmSet(coasterStatusLifeNumSprGrp, 1, value % 10, 0);
        HuPrcVSleep();
    }
}

// Process: shows the coins of the Mini-Game Coaster.
void coasterStatus_CoinProc(void) {
    s32 value;

    while (TRUE) {
        value = coasterWork.coins;
        if (value < 0) {
            value = 0;
        }
        if (value >= 100) {
            value = 99;
        }
        if (value >= 10) {
            HuSprAnmModeSet(coasterStatusCoinNumSprGrp, 0, HUSPR_ANM_FRAMES);
            HuSprAnmSet(coasterStatusCoinNumSprGrp, 0, value / 10, 0);
            SprAttrReset(coasterStatusCoinNumSprGrp, 1, HUSPR_ATTR_DISPOFF);
        } else {
            HuSprAnmModeSet(coasterStatusCoinNumSprGrp, 0, HUSPR_ANM_FRAMES);
            HuSprAnmSet(coasterStatusCoinNumSprGrp, 0, value % 10, 0);
            SprAttrSet(coasterStatusCoinNumSprGrp, 1, HUSPR_ATTR_DISPOFF);
        }
        HuSprAnmModeSet(coasterStatusCoinNumSprGrp, 1, HUSPR_ANM_FRAMES);
        HuSprAnmSet(coasterStatusCoinNumSprGrp, 1, value % 10, 0);
        HuPrcVSleep();
    }
}

// Creates the text for the world and the minigame.
void coasterStatus_WorldCreate(void) {
    void *data;
    s32 i;

    GMesStrCreateFirst(&coasterStatusWorldStr, "WORLD", 0, -1, -1);
    SprPosSet(coasterStatusWorldStr.strGId[0], 0, 160, 24);
    for (i = 1; i < 6; i++) {
        SprPrioSet(coasterStatusWorldStr.strGId[0], i, 10);
    }
    GMesStrCreateFirst(&coasterStatusWorldDashStr, "=", 0, -1, -1);
    SprPosSet(coasterStatusWorldDashStr.strGId[0], 0, 160, 40);
    SprPrioSet(coasterStatusWorldDashStr.strGId[0], 1, 10);
    data = DataRead(0x38);
    coasterStatusWorldSprRes = SprAnimRead(data);
    DataClose(data);
    coasterStatusWorldSprGrp = SprCreate(2, 5);
    for (i = 0; i < 2; i++) {
        SprAnimSet(coasterStatusWorldSprGrp, i, coasterStatusWorldSprRes, 0);
        HuSprAnmModeSet(coasterStatusWorldSprGrp, i, HUSPR_ANM_FRAMES);
        SprPrioSet(coasterStatusWorldSprGrp, i, 10);
        SprAttrSet(coasterStatusWorldSprGrp, i, HUSPR_ATTR_XLU);
        if (i == 0) {
            SprPosSet(coasterStatusWorldSprGrp, i, 144, 40);
        } else {
            SprPosSet(coasterStatusWorldSprGrp, i, 32, 0);
        }
    }
    coasterStatusWorldProc = omAddPrcObj(coasterStatus_WorldProc, 0, 0, 0);
    omPrcSetStatBit(coasterStatusWorldProc, OM_STAT_NO_ALL_PAUSE);
}

// Creates the picture of the character and the number of lives.
void coasterStatus_LifeCreate(void) {
    void *data;
    s32 i;

    coasterStatusLifeSprGrp = SprCreate(1, 5);
    SprPosSet(coasterStatusLifeSprGrp, 0, 34, 26);
    data = DataRead(coasterStatusLifeFileTbl[coasterWork.character[0]]);
    coasterStatusLifeSprRes = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(coasterStatusLifeSprGrp, 0, coasterStatusLifeSprRes, 0);
    HuSprAnmModeSet(coasterStatusLifeSprGrp, 0, HUSPR_ANM_FRAMES);
    SprPrioSet(coasterStatusLifeSprGrp, 0, 16);
    SprAttrSet(coasterStatusLifeSprGrp, 0, HUSPR_ATTR_XLU);
    GMesStrCreateFirst(&coasterStatusLifeStr, "X", 0, -1, -1);
    SprPosSet(coasterStatusLifeStr.strGId[0], 0, 50, 26);
    SprPrioSet(coasterStatusLifeStr.strGId[0], 1, 10);
    data = DataRead(0x38);
    coasterStatusLifeNumSprRes = SprAnimRead(data);
    DataClose(data);
    coasterStatusLifeNumSprGrp = SprCreate(2, 5);
    for (i = 0; i < 2; i++) {
        SprAnimSet(coasterStatusLifeNumSprGrp, i, coasterStatusLifeNumSprRes, 0);
        HuSprAnmModeSet(coasterStatusLifeNumSprGrp, i, HUSPR_ANM_FRAMES);
        SprPrioSet(coasterStatusLifeNumSprGrp, i, 10);
        SprAttrSet(coasterStatusLifeNumSprGrp, i, HUSPR_ATTR_XLU);
        if (i == 0) {
            SprPosSet(coasterStatusLifeNumSprGrp, i, 66, 26);
        } else {
            SprPosSet(coasterStatusLifeNumSprGrp, i, i * 16, 0);
        }
    }
    coasterStatusLifeProc = omAddPrcObj(coasterStatus_LifeProc, 0, 0, 0);
    omPrcSetStatBit(coasterStatusLifeProc, OM_STAT_NO_ALL_PAUSE);
}

// Creates the coin and the number of coins.
void coasterStatus_CoinCreate(void) {
    void *data;
    s32 i;

    data = DataRead(0xA0010);
    coasterStatusCoinSprRes = SprAnimRead(data);
    DataClose(data);
    coasterStatusCoinSprGrp = SprCreate(1, 5);
    SprAnimSet(coasterStatusCoinSprGrp, 0, coasterStatusCoinSprRes, 0);
    HuSprAnmModeSet(coasterStatusCoinSprGrp, 0, HUSPR_ANM_FRAMES);
    SprPrioSet(coasterStatusCoinSprGrp, 0, 17);
    SprAttrSet(coasterStatusCoinSprGrp, 0, HUSPR_ATTR_XLU);
    SprScaleSet(coasterStatusCoinSprGrp, 0, 0.5f, 0.5f);
    SprPosSet(coasterStatusCoinSprGrp, 0, 240, 26);
    HuSprAnmSpeedSet(coasterStatusCoinSprGrp, 0, 0.0f);
    GMesStrCreateFirst(&coasterStatusCoinStr, "X", 0, -1, -1);
    SprPosSet(coasterStatusCoinStr.strGId[0], 0, 256, 26);
    SprPrioSet(coasterStatusCoinStr.strGId[0], 1, 10);
    data = DataRead(0x38);
    coasterStatusCoinNumSprRes = SprAnimRead(data);
    DataClose(data);
    coasterStatusCoinNumSprGrp = SprCreate(2, 5);
    for (i = 0; i < 2; i++) {
        SprAnimSet(coasterStatusCoinNumSprGrp, i, coasterStatusCoinNumSprRes, 0);
        HuSprAnmModeSet(coasterStatusCoinNumSprGrp, i, HUSPR_ANM_FRAMES);
        SprPrioSet(coasterStatusCoinNumSprGrp, i, 10);
        SprAttrSet(coasterStatusCoinNumSprGrp, i, HUSPR_ATTR_XLU);
        if (i == 0) {
            SprPosSet(coasterStatusCoinNumSprGrp, i, 272, 26);
        } else {
            SprPosSet(coasterStatusCoinNumSprGrp, i, i * 16, 0);
        }
    }
    coasterStatusCoinProc = omAddPrcObj(coasterStatus_CoinProc, 0, 0, 0);
    omPrcSetStatBit(coasterStatusCoinProc, OM_STAT_NO_ALL_PAUSE);
}

// Creates the status display of the Mini-Game Coaster.
void coasterStatus_Create(void) {
    coasterStatus_LifeCreate();
    coasterStatus_CoinCreate();
    coasterStatus_WorldCreate();
}

// Removes the text for the world and the minigame.
void coasterStatus_WorldKill(void) {
    GMesKillAllSpr(&coasterStatusWorldStr);
    GMesKillAllSpr(&coasterStatusWorldDashStr);
    SprAnimKill(coasterStatusWorldSprRes);
    SprKill(coasterStatusWorldSprGrp);
    omDelPrcObj(coasterStatusWorldProc);
}

// Removes the number of lives.
void coasterStatus_LifeKill(void) {
    SprAnimKill(coasterStatusLifeSprRes);
    SprKill(coasterStatusLifeSprGrp);
    GMesKillAllSpr(&coasterStatusLifeStr);
    SprAnimKill(coasterStatusLifeNumSprRes);
    SprKill(coasterStatusLifeNumSprGrp);
    omDelPrcObj(coasterStatusLifeProc);
}

// Removes the number of coins.
void coasterStatus_CoinKill(void) {
    GMesKillAllSpr(&coasterStatusCoinStr);
    SprAnimKill(coasterStatusCoinNumSprRes);
    SprKill(coasterStatusCoinNumSprGrp);
    SprAnimKill(coasterStatusCoinSprRes);
    SprKill(coasterStatusCoinSprGrp);
    omDelPrcObj(coasterStatusCoinProc);
}

// Removes the status display of the Mini-Game Coaster.
void coasterStatus_Kill(void) {
    coasterStatus_LifeKill();
    coasterStatus_CoinKill();
    coasterStatus_WorldKill();
}

// Loads the picture of a player's item and shows it in the status box.
void MBStatusItemSprCreate(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    s16 group = status->spriteGroup;
    void *data;

    if (gPlayers[playerNo].item != -1) {
        data = DataRead(mbItemIconFileTbl[gPlayers[playerNo].item]);
    } else {
        data = DataRead(0xA0132);
    }
    status->itemAnim[0] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, STATUS_SPR_ITEM, status->itemAnim[0], 0);
    SprPrioSet(group, STATUS_SPR_ITEM, playerNo * 5 + 0x478D);
    SprAttrSet(group, STATUS_SPR_ITEM, HUSPR_ATTR_XLU);
    SprRotSet(group, STATUS_SPR_ITEM, 0.0f);
    if (gPlayers[playerNo].item != -1) {
        SprPosSet(group, STATUS_SPR_ITEM, 24, 0);
    } else {
        SprPosSet(group, STATUS_SPR_ITEM, 22, 0);
    }
    SprScaleSet(group, STATUS_SPR_ITEM, 1.0f, 1.0f);
    HuSprAnmSpeedSet(group, STATUS_SPR_ITEM, 0.0f);
    if (playerNo == GwSystem.current_player_index) {
        HuSprAlphaSet(group, STATUS_SPR_ITEM, 0x100);
    } else {
        HuSprAlphaSet(group, STATUS_SPR_ITEM, 0x80);
    }
}

// Loads the picture of a player's item again after the item changed.
void MBStatusItemSprReinit(s32 playerNo) {
    BoardStatus *status = &mbStatusData[playerNo];
    s16 group = status->spriteGroup;
    void *data;

    if (status->itemAnim[0] != -1) {
        SprAnimKill(status->itemAnim[0]);
        status->itemAnim[0] = -1;
    }
    if (gPlayers[playerNo].item != -1) {
        data = DataRead(mbItemIconFileTbl[gPlayers[playerNo].item]);
        status->itemAnim[0] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(group, STATUS_SPR_ITEM, status->itemAnim[0], 0);
    }
}

// Switch a box between its normal face and its item list.
void MBStatusItemDispSet(s32 playerNo, s32 dispF) {
    BoardStatus *status;
    s32 i;

    status = &mbStatusData[playerNo];
    if (status->itemDispF != dispF) {
        status->itemDispF = dispF;
        switch (dispF) {
            case FALSE:
                if (status->itemAnim[0] != -1) {
                    SprAnimKill(status->itemAnim[0]);
                    status->itemAnim[0] = -1;
                    SprAttrSet(status->spriteGroup, STATUS_SPR_ITEM, HUSPR_ATTR_DISPOFF);
                }
                MBStatusIconSprCreate(playerNo);
                MBStatusNumSprCreate(playerNo);
                MBStatusRankSprCreate(playerNo);
                MBStatusItemIconSprCreate(playerNo);
                break;

            case TRUE:
                for (i = 0; i < 2; i++) {
                    status->itemAnim[i] = -1;
                    SprAttrSet(status->spriteGroup, STATUS_SPR_COIN + i, HUSPR_ATTR_DISPOFF);
                    HuSprAnmModeSet(status->spriteGroup, STATUS_SPR_COIN + i, HUSPR_ANM_STOP);
                }
                SprAnimKill(status->numAnim);
                for (i = 0; i < 5; i++) {
                    SprAttrSet(status->spriteGroup, STATUS_SPR_COIN_NUM + i, HUSPR_ATTR_DISPOFF);
                    HuSprAnmModeSet(status->spriteGroup, STATUS_SPR_COIN_NUM + i, HUSPR_ANM_STOP);
                }
                status->numAnim = -1;
                SprAttrSet(status->spriteGroup, STATUS_SPR_RANK, HUSPR_ATTR_DISPOFF);
                HuSprAnmModeSet(status->spriteGroup, STATUS_SPR_RANK, HUSPR_ANM_STOP);
                status->unk_3C = -1;
                SprAttrSet(status->spriteGroup, STATUS_SPR_ITEM_ICON, HUSPR_ATTR_DISPOFF);
                HuSprAnmModeSet(status->spriteGroup, STATUS_SPR_ITEM_ICON, HUSPR_ANM_STOP);
                status->unk_42 = -1;
                MBStatusItemSprCreate(playerNo);
                break;
        }
    }
}

// Switch all four status boxes between the normal face and the item list.
void MBStatusItemDispSetAll(s32 dispF) {
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        MBStatusItemDispSet(i, dispF);
    }
}

// Return whether a player's status box shows the item list.
s32 MBStatusItemDispGet(s32 playerNo) {
    return mbStatusData[playerNo].itemDispF;
}

// Get the position of one sprite in a sprite group.
void MBStatusSprPosGet(s16 sprGrp, s16 memberNo, f32 *x, f32 *y) {
    HuSprite *sprite = HuSprGrpData[sprGrp]->members[memberNo];

    *x = sprite->posX;
    *y = sprite->posY;
}

// Move a player's item picture by an offset.
void MBStatusItemOfsApply(s32 playerNo, f32 xOfs, f32 yOfs) {
    f32 x;
    f32 y;
    s16 group;

    group = mbStatusData[playerNo].spriteGroup;
    MBStatusSprPosGet(group, STATUS_SPR_ITEM, &x, &y);
    x += xOfs;
    y += yOfs;
    SprPosSet(group, STATUS_SPR_ITEM, x, y);
}

// Get the position of a player's item picture.
void MBStatusItemSprPosGet(s32 playerNo, f32 *x, f32 *y) {
    MBStatusSprPosGet(mbStatusData[playerNo].spriteGroup, STATUS_SPR_ITEM, x, y);
}

// Set the position of a player's item picture.
void MBStatusItemPosSet(s32 playerNo, s16 x, s16 y) {
    SprPosSet(mbStatusData[playerNo].spriteGroup, STATUS_SPR_ITEM, x, y);
}

// Set the transparency level of a player's item picture.
void MBStatusItemTPLvlSet(s32 playerNo, s16 alpha) {
    HuSprAlphaSet(mbStatusData[playerNo].spriteGroup, STATUS_SPR_ITEM, alpha);
}

// Set the rotation of a player's item picture.
void MBStatusItemRotSet(s32 playerNo, f32 rot) {
    SprRotSet(mbStatusData[playerNo].spriteGroup, STATUS_SPR_ITEM, rot);
}
