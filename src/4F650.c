/*
 * Board: banners for a player's turn, the last turns and the type of minigame.
 *
 * Mario Party 3: in src/overlays/ovl_80_shared_board/F5E80.c.
 */
#include "common.h"
#include "game/gamemes.h"
#include "game/audio.h"
#include "game/board.h"
#include "libfuncs.h"

typedef struct TelopData {
    s32 state;
    s32 playerNo;
    char unk_08[8];
} TelopData;

extern s16 mbTelopStrNo;
extern u8 mbTelopStat;
extern s16 mbTelopPlayerSprGrp;
extern s16 mbTelopPlayerSprRes[];
extern omObjData* mbTelopPlayerObj;
extern omObjData* mbTelopLast5Obj;
extern GAMEMES mbTelopMgTypeStr;
extern u8 mbTelopHideF;
extern s32 mbTelopTurnsLeft;
extern s16 mbTelopLast5SprGrp;
extern s16 mbTelopLast5SprRes;
extern s16 mbTelopLast5StarSprGrp[5];
extern s16 mbTelopLast5StarSprRes;

extern char *mbTelopMgTypeStrTbl[];
extern s8 mbTelopMgTypeWordNumTbl[];
extern char *mbTelopTurnStrTbl[]; // TURN, TURNS, LAST
extern s8 mbTelopMgTypeXTbl[];
extern s16 mbTelopLast5PosTbl[][2];
extern GAMEMES mbTelopLast5Str[3];
extern s16 mbTelopLast5StrNo[3];
extern char mbTelopLast5NumBuf[];

void sMBTelopKoopaProc(void);
void MBTelopLast5Create(void);
void MBTelopPlayerCreate(s32 playerNo);
void sMBTelopLast5Proc(void);
void MBTelopPlayerMain(omObjData *obj);

// Forget all banner sprites and objects. Run at board setup.
void MBTelopInit(void) {
    mbTelopStrNo = -1;
    mbTelopStat = 0;
    mbTelopPlayerSprGrp = -1;
    mbTelopPlayerSprRes[0] = mbTelopPlayerSprRes[1] = -1;
    mbTelopPlayerObj = NULL;
    mbTelopLast5Obj = NULL;
}

// Free whatever banner sprites and objects still exist. Run when the board closes.
void MBTelopClose(void) {
    if (mbTelopStat & 0x20) {
        GMesKillAllSpr(&mbTelopMgTypeStr);
    }
    if (mbTelopStat & 0x10) {
        SprKill(mbTelopPlayerSprGrp);
        SprAnimKill(mbTelopPlayerSprRes[0]);
        SprAnimKill(mbTelopPlayerSprRes[1]);
    }
    if (mbTelopPlayerObj != NULL) {
        omDelObj(mbTelopPlayerObj);
        mbTelopPlayerObj = NULL;
    }
    if (mbTelopLast5Obj != NULL) {
        omDelObj(mbTelopLast5Obj);
        mbTelopLast5Obj = NULL;
    }
    mbTelopStat &= ~(0x20 | 0x10);
}

// Last turns banner: pulse the number (state 0), fade out (1), or delete the sprites and itself (2).
void MBTelopLast5Main(omObjData *obj) {
    s32 i;

    switch (obj->work[0]) {
        case 0:
            obj->rot.x += 30.0f;
            obj->scale.x = sindf(obj->rot.x) * 0.5f + 1.0f;
            for (i = 1; i <= (mbTelopTurnsLeft + 1) / 10 + 1; i++) {
                SprScaleSet(mbTelopLast5Str[2].strGId[mbTelopLast5StrNo[2]], i, obj->scale.x, obj->scale.x);
            }
            if (obj->rot.x >= 360.0f) {
                obj->rot.x -= 360.0f;
            }
            break;
        case 1:
            for (i = 1; i <= (mbTelopTurnsLeft + 1) / 10 + 1; i++) {
                HuSprAlphaSet(mbTelopLast5Str[2].strGId[mbTelopLast5StrNo[2]], i, obj->work[1]);
            }
            for (i = 1; i < 5; i++) {
                HuSprAlphaSet(mbTelopLast5Str[0].strGId[mbTelopLast5StrNo[0]], i, obj->work[1]);
                HuSprAlphaSet(mbTelopLast5Str[1].strGId[mbTelopLast5StrNo[1]], i, obj->work[1]);
            }
            obj->work[1] -= 10;
            if (obj->work[1] == 0) {
                obj->work[0] = 2;
            }
            break;
        case 2:
            GMesKillAllSpr(&mbTelopLast5Str[0]);
            GMesKillAllSpr(&mbTelopLast5Str[1]);
            GMesKillAllSpr(&mbTelopLast5Str[2]);
            mbTelopLast5Obj = NULL;
            omDelObj(obj);
            break;
    }
}

// The banner of a turn: grow it, hold it until a button (or a time limit), then remove it.
void MBTelopPlayerMain(omObjData *obj) {
    s32 i;

    switch (obj->work[0]) {
        case 0:
            obj->scale.x += 0.2f;
            SprScaleSet(mbTelopPlayerSprGrp, 0, obj->scale.x, obj->scale.x);
            if (obj->scale.x >= 1.0f) {
                obj->work[0] = 1;
                obj->work[1] = 12;
            }
            break;
        case 1:
            if (obj->work[3] == 6) {
                obj->work[1]--;
                for (i = 0; i < 4; i++) {
                    if (!(gPlayers[i].flags & PLAYER_IS_CPU)) {
                        break;
                    }
                }
                if (i != 4) {
                    for (i = 0; i < 4; i++) {
                        if (!(gPlayers[i].flags & PLAYER_IS_CPU) && (HuPadBtnDown[gPlayers[i].port] & (A_BUTTON | B_BUTTON))) {
                            obj->work[0] = 2;
                        }
                    }
                } else if (obj->work[1] == 0) {
                    obj->work[0] = 2;
                }
                if (obj->work[2] == 0) {
                    SprPosSet(mbTelopPlayerSprGrp, 0, 160, (s32)(sindf(obj->rot.x) * 5.0f + 0.5f) + 120);
                    obj->rot.x += 10.0f;
                    if (obj->rot.x >= 360.0f) {
                        obj->rot.x -= 360.0f;
                    }
                } else {
                    obj->work[2]--;
                }
            } else {
                if (obj->work[1] != 0) {
                    obj->work[1]--;
                } else if ((gPlayers[obj->work[3]].flags & PLAYER_IS_CPU) || (HuPadBtnDown[gPlayers[obj->work[3]].port] & (A_BUTTON | B_BUTTON))) {
                    obj->work[0] = 2;
                }
            }
            break;
        case 2:
            SprKill(mbTelopPlayerSprGrp);
            SprAnimKill(mbTelopPlayerSprRes[0]);
            mbTelopPlayerSprGrp = -1;
            mbTelopPlayerSprRes[0] = -1;
            if (mbTelopLast5Obj != NULL) {
                GMesKillAllSpr(&mbTelopLast5Str[0]);
                GMesKillAllSpr(&mbTelopLast5Str[1]);
                GMesKillAllSpr(&mbTelopLast5Str[2]);
                omDelObj(mbTelopLast5Obj);
                mbTelopLast5Obj = NULL;
            }
            mbTelopPlayerObj = NULL;
            omDelObj(obj);
            break;
    }
}

// Ask the banner to leave.
void MBTelopHideReq(void) {
    mbTelopHideF = 1;
}

// Minigame type banner: a bar slides in from the right, five small pictures appear on it one after
// the other and bob, and the text opens up.
void MBTelopMgTypeMain(omObjData *obj) {
    f32 scale;
    s16 alpha;
    s32 i;

    if (obj->trans.x >= -100.0f) {
        obj->trans.x -= 16.0f;
    }
    SprPosSet(mbTelopLast5SprGrp, 0, obj->trans.x, 60);
    if (obj->work[3] != 0) {
        obj->work[3]--;
    } else {
        obj->trans.z += 16.0f;
        if (obj->trans.z >= 1000.0f) {
            obj->trans.z = 1000.0f;
        }
        obj->rot.y += 8.0f;
        if (obj->rot.y >= 360.0f) {
            obj->rot.y -= 360.0f;
        }
        for (i = 0; i < 5; i++) {
            alpha = (s32)obj->trans.z - i * 24;
            if (alpha > 256) {
                alpha = 256;
            }
            if (alpha < 0) {
                alpha = 0;
            }
            scale = (obj->trans.z - i * 24) / 256.0f;
            if (scale >= 1.0f) {
                scale = 1.0f;
            }
            if (scale <= 0.0f) {
                scale = 0.0f;
            }
            obj->trans.y = sindf(i * 90 + obj->rot.y) * 5.0f;
            SprPosSet(mbTelopLast5StarSprGrp[i], 0, 245 - i * 40, obj->trans.y + 60.0f);
            HuSprAlphaSet(mbTelopLast5StarSprGrp[i], 0, alpha);
            SprScaleSet(mbTelopLast5StarSprGrp[i], 0, scale, scale);
        }
    }
    if (obj->work[2] != 0) {
        obj->work[2]--;
    } else {
        obj->scale.x += 0.05f;
        if (obj->scale.x >= 1.0f) {
            obj->scale.x = 1.0f;
            obj->rot.z += 20.0f;
            if (obj->rot.z >= 360.0f) {
                obj->rot.z -= 360.0f;
            }
        }
        SprPosSet(mbTelopMgTypeStr.strGId[mbTelopStrNo], 0, obj->rot.x + 80.0f, sindf(obj->rot.z) * 2.0f + 60.0f);
        for (i = 1; i <= mbTelopMgTypeWordNumTbl[obj->work[0]]; i++) {
            SprScaleSet(mbTelopMgTypeStr.strGId[obj->work[1]], i, 1.0f, obj->scale.x);
        }
    }
}

const char mbTelopMgTypeStrItem[] = " ITEM  GAME ";
const char mbTelopMgTypeStrBattle[] = " BATTLE GAME";
const char mbTelopMgTypeStrSingle[] = "1PLAYER GAME";
const char mbTelopMgTypeStr2vs2[] = " 2  VS  2  GAME";
const char mbTelopMgTypeStr1vs3[] = " 1  VS  3  GAME";
const char mbTelopMgTypeStr4P[] = "4=PLAYER GAME";
const char mbTelopTurnStrTurn[] = "TURN";
const char mbTelopTurnStrTurns[] = "TURNS";
const char mbTelopTurnStrLast[] = "LAST";

// Extra banner for the last turns.
void MBTelopLast5Create(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (i != 2) {
            if (i == 1 && mbTelopTurnsLeft == 0) {
                mbTelopLast5StrNo[i] = GMesStrCreateFirst(&mbTelopLast5Str[i], mbTelopTurnStrTbl[2], 1, -1, -1);
            } else {
                mbTelopLast5StrNo[i] = GMesStrCreateFirst(&mbTelopLast5Str[i], mbTelopTurnStrTbl[i], 1, -1, -1);
            }
        } else {
            sprintf(mbTelopLast5NumBuf, "%d", mbTelopTurnsLeft + 1);
            mbTelopLast5StrNo[i] = GMesStrCreateFirst(&mbTelopLast5Str[i], mbTelopLast5NumBuf, 1, -1, -1);
        }
        if (mbTelopTurnsLeft == 0) {
            SprPosSet(mbTelopLast5Str[i].strGId[mbTelopLast5StrNo[i]], 0, mbTelopLast5PosTbl[i + 3][0], mbTelopLast5PosTbl[i + 3][1]);
        } else {
            SprPosSet(mbTelopLast5Str[i].strGId[mbTelopLast5StrNo[i]], 0, mbTelopLast5PosTbl[i][0], mbTelopLast5PosTbl[i][1]);
        }
    }
    mbTelopLast5Obj = omAddObj(-0x8000, 0, 0, -1, MBTelopLast5Main);
    mbTelopLast5Obj->rot.x = 0.0f;
    mbTelopLast5Obj->work[0] = 0;
}

// Makes the turn banner for a player. 6 and 7 are banners with a picture of their own.
void MBTelopPlayerCreate(s32 playerNo) {
    omObjData *obj;
    void *data;
    u16 files[8] = { 0x133, 0x134, 0x135, 0x136, 0x137, 0x138, 0x138, 0x139 };

    mbTelopPlayerSprGrp = SprCreate(1, 5);
    if (playerNo >= 6) {
        data = DataRead(files[playerNo] | 0xA0000);
    } else {
        data = DataRead(files[gPlayers[playerNo].character] | 0xA0000);
    }
    mbTelopPlayerSprRes[0] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(mbTelopPlayerSprGrp, 0, mbTelopPlayerSprRes[0], 0);
    SprPrioSet(mbTelopPlayerSprGrp, 0, 0x10);
    SprAttrSet(mbTelopPlayerSprGrp, 0, HUSPR_ATTR_XLU);
    SprPosSet(mbTelopPlayerSprGrp, 0, 0xA0, 0x78);
    obj = omAddObj(-0x8000, 0, 0, -1, MBTelopPlayerMain);
    mbTelopPlayerObj = obj;
    obj->scale.x = 0;
    obj->rot.x = 180.0f;
    obj->work[2] = 30;
    obj->work[0] = 1;
    obj->work[1] = 12;
    if (mbTelopLast5Obj != NULL) {
        obj->work[1] = 24;
    }
    obj->work[3] = playerNo;
    if (playerNo >= 4) {
        obj->work[3] = 4;
    }
}

// Nonzero while the minigame type banner is up.
s32 MBTelopPlayerCheck(void) {
    return mbTelopStat & 4;
}

// Delete the turn banner at once.
void MBTelopPlayerKill(void) {
    SprKill(mbTelopPlayerSprGrp);
    SprAnimKill(mbTelopPlayerSprRes[0]);
    SprAnimKill(mbTelopPlayerSprRes[1]);
    omDelObj(mbTelopPlayerObj);
    mbTelopPlayerObj = NULL;
    mbTelopStat &= ~(0x20 | 0x10 | 0x08 | 0x04);
}

// Show the minigame type banner and build the matching roulette list.
void MBTelopMgTypeCreate(s32 forceType) {
    omObjData *obj;
    void *data;
    s32 type;
    s32 i;

    if (mbTelopStat & 4) {
        return;
    }
    type = MBStatusMgTypeGet();
    if (type == -1 || forceType != 0) {
        if (forceType == 0) {
            return;
        }
        type = forceType + 2;
    }
    mbTelopLast5SprGrp = SprCreate(1, 5);
    data = DataRead(0xA0162);
    mbTelopLast5SprRes = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(mbTelopLast5SprGrp, 0, mbTelopLast5SprRes, 0);
    SprPrioSet(mbTelopLast5SprGrp, 0, 4);
    SprAttrSet(mbTelopLast5SprGrp, 0, HUSPR_ATTR_XLU);
    SprPosSet(mbTelopLast5SprGrp, 0, 400, 60);
    data = DataRead(0xA0163);
    mbTelopLast5StarSprRes = SprAnimRead(data);
    DataClose(data);
    for (i = 0; i < 5; i++) {
        mbTelopLast5StarSprGrp[i] = SprCreate(1, 5);
        SprAnimSet(mbTelopLast5StarSprGrp[i], 0, mbTelopLast5StarSprRes, 0);
        HuSprColorSet(mbTelopLast5StarSprGrp[i], 0, 0xFF, 0xFF, 0xFF);
        SprPrioSet(mbTelopLast5StarSprGrp[i], 0, 6);
        SprAttrSet(mbTelopLast5StarSprGrp[i], 0, HUSPR_ATTR_XLU);
        SprPosSet(mbTelopLast5StarSprGrp[i], 0, 245 - i * 40, 60);
        HuSprAlphaSet(mbTelopLast5StarSprGrp[i], 0, 0);
        SprScaleSet(mbTelopLast5StarSprGrp[i], 0, 0.0f, 0.0f);
    }
    mbTelopStrNo = GMesStrCreateFirst(&mbTelopMgTypeStr, mbTelopMgTypeStrTbl[type], 0, 0, 0);
    SprPosSet(mbTelopMgTypeStr.strGId[mbTelopStrNo], 0, mbTelopMgTypeXTbl[type] + 80, 60);
    for (i = 1; i <= mbTelopMgTypeWordNumTbl[type]; i++) {
        SprScaleSet(mbTelopMgTypeStr.strGId[mbTelopStrNo], i, 1.0f, 0.0f);
    }
    obj = omAddObj(-0x8000, 0, 0, -1, MBTelopMgTypeMain);
    mbTelopPlayerObj = obj;
    obj->scale.x = 0.0f;
    obj->trans.x = 400.0f;
    obj->trans.z = 0.0f;
    obj->rot.x = mbTelopMgTypeXTbl[type];
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    obj->work[0] = type;
    obj->work[1] = mbTelopStrNo;
    obj->work[2] = 15;
    obj->work[3] = 7;
    mbTelopStat = 0x26;
    if (type >= 3) {
        MBMgCallListCreate(type - 3);
    } else {
        MBMgCallListCreate(-1);
    }
    HuAudFXPlay(0x3AF);
}

// Banner flags 8 and 4; nonzero while the minigame type banner is busy.
s32 MBTelopMgTypeStatGet(void) {
    return mbTelopStat & (8 | 4);
}

// Delete the minigame type banner.
void MBTelopMgTypeKill(void) {
    s32 i;

    SprKill(mbTelopLast5SprGrp);
    SprAnimKill(mbTelopLast5SprRes);
    for (i = 0; i < 5; i++) {
        SprKill(mbTelopLast5StarSprGrp[i]);
    }
    SprAnimKill(mbTelopLast5StarSprRes);
    omDelObj(mbTelopPlayerObj);
    mbTelopPlayerObj = NULL;
    GMesKillAllSpr(&mbTelopMgTypeStr);
    mbTelopStat &= ~0x3C;
}

// Shows the banner for a turn that belongs to no player.
void sMBTelopKoopaProc(void) {
    TelopData *work = HuPrcCurrentGet()->user_data;

    while (TRUE) {
        switch (work->state) {
            case 0:
                MBTelopPlayerCreate(work->playerNo);
                work->state++;
                break;
            case 1:
                if (mbTelopPlayerSprGrp == -1) {
                    omDelPrcObj(NULL);
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Unused in the game: starts banner 6.
Process *MBTelopKoopaCreate(void) {
    Process *proc;
    TelopData *data;

    proc = omAddPrcObj(sMBTelopKoopaProc, 0, 0, 0x40);
    data = HuMemMemoryAlloc(proc->heap, sizeof(TelopData));
    proc->user_data = data;
    data->state = 0;
    data->playerNo = 6;
    return proc;
}

// Unused in the game: starts the banner with number 5, which reads past the players.
Process *MBTelopKoopaTurnCreate(void) {
    Process *proc;
    TelopData *data;

    proc = omAddPrcObj(sMBTelopKoopaProc, 0, 0, 0x40);
    data = HuMemMemoryAlloc(proc->heap, sizeof(TelopData));
    proc->user_data = data;
    data->state = 0;
    data->playerNo = 5;
    return proc;
}

// Start of turn: play a sound, show the player's banner (and the last turns one for player 0 with 0 to 4 or 9 turns left), then end.
void MBTelopMain(void) {
    s32 mode;
    TelopData* data;

    data = HuPrcCurrentGet()->user_data;
    while (1) {
        mode = data->state;
        switch (mode) {
        case 0:
            HuAudFXPlay(0x340);
            if (data->playerNo == 0) {
                s32 turnsRemaining = GwSystem.total_turns - GwSystem.current_turn;
                mbTelopTurnsLeft = turnsRemaining;
                if (turnsRemaining >= 0) {
                    if (turnsRemaining < 5) {
                        MBTelopLast5Create();
                    } else if (turnsRemaining == 9) {
                        MBTelopLast5Create();
                    }
                }
            }
            MBTelopPlayerCreate(data->playerNo);
            data->state++;
            break;
        case 1:
            if (mbTelopPlayerSprGrp == -1) {
                omDelPrcObj(NULL);
            }
            break;
        }
        HuPrcVSleep();
    }
}

// Show the banner for a player's turn (with the last turns banner when due).
Process *MBTelopCreate(s32 playerNo) {
    Process *process = omAddPrcObj(MBTelopMain, 0, 0, 0x40);
    TelopData *work = HuMemMemoryAlloc(process->heap, sizeof(TelopData));

    process->user_data = work;
    work->state = 0;
    if (playerNo >= 0 && playerNo < 4) {
        work->playerNo = playerNo;
    } else {
        work->playerNo = 7;
    }
    return process;
}

// Process for the announcement of the last turns alone.
void sMBTelopLast5Proc(void) {
    TelopData *work = HuPrcCurrentGet()->user_data;

    mbTelopTurnsLeft = GwSystem.total_turns - GwSystem.current_turn;
    switch (mbTelopTurnsLeft) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 9:
            break;
        default:
            work->state = 1;
            break;
    }
    while (TRUE) {
        switch (work->state) {
            case 0:
                HuAudFXPlay(0x33F);
                MBTelopLast5Create();
                work->state++;
                break;
            case 1:
                if (mbTelopPlayerObj == NULL) {
                    omDelPrcObj(NULL);
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Unused in the game: starts the announcement of the last turns alone.
Process *MBTelopLast5ProcCreate(void) {
    Process *proc;
    TelopData *data;

    proc = omAddPrcObj(sMBTelopLast5Proc, 0, 0, 0x40);
    data = HuMemMemoryAlloc(proc->heap, sizeof(TelopData));
    proc->user_data = data;
    data->state = 0;
    return proc;
}
