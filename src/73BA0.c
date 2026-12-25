/*
 * Voices of the characters, played with a delay so they don't all start at once, and helpers for the
 * spaces and windows of the Mini-Game Coaster.
 *
 * Mario Party 3: src/pause.c for the voices.
 */
#include "common.h"
#include "game/board.h"
#include "game/window.h"
#include "game/pause.h"
#include "game/save.h"
#include "game/sysflag.h"

typedef struct CoasterMg {
    /* 0x00 */ s8 mgNo;
    /* 0x01 */ s8 index;
    /* 0x02 */ s8 level;
} CoasterMg; // Size 0x3

extern CharVoiceLine CharVoicePendingTbl[];
extern omObjData *CharVoiceObj;
extern u8 CharVoiceLineTbl[];
extern s16 coasterMgNo;
extern u8 CharVoiceChrTbl[];
extern u8 charVoiceBlockTbl[];
extern u16 CharVoiceSoundTbl[];
extern u8 *CharVoiceDelayTbl[];

extern CoasterMg coasterMgTbl[]; // the minigames of the Mini-Game Coaster

s16 CharVoiceDecode(u32 code, CharVoiceLine *out);
omObjData *CharVoicePlayEx(u32 code, s16 pan, s16 vol, s16 channel);
void CharVoiceUpdate(omObjData *obj);

// Finds the voice line matching the low byte of a sound code, or -1.
s32 CharVoiceLineFind(s32 code) {
    u32 i;

    for (i = 0; i < 13; i++) {
        if ((code & 0xFF) == CharVoiceLineTbl[i]) {
            break;
        }
    }
    if (i >= 13) {
        i = -1;
    }
    return i;
}

// Empties the pending voice slots.
void CharVoiceInit(void) {
    s32 i;

    CharVoiceObj = NULL;
    for (i = 0; i < 6; i++) {
        CharVoicePendingTbl[i].fxNo = -1;
    }
}

// Splits a sound code into a voice line (low byte) and a character (third byte), and looks up the base sound id and start delay. Returns the delay, or -1 if this character has no such line.
s16 CharVoiceDecode(u32 code, CharVoiceLine *out) {
    s32 index;
    s32 chr;
    s32 i;
    s16 base;
    s16 ofs;

    index = CharVoiceLineFind(code);
    if (index < 0) {
        return -1;
    }
    chr = (code >> 16) & 0xFF;
    for (i = 0; i < 6; i++) {
        if (chr == CharVoiceChrTbl[i]) {
            break;
        }
    }
    if (i >= 6) {
        return -1;
    }
    chr = i;
    for (i = 1; i < 3; i++) {
        if (index < charVoiceBlockTbl[i]) {
            break;
        }
    }
    i--;
    base = CharVoiceSoundTbl[i];
    ofs = CharVoiceDelayTbl[chr][index];
    i = ofs;
    if (i == 0xFF) {
        ofs = -1;
        base = -1;
    }
    if (out != NULL) {
        out->fxNo = base;
        out->chr = chr;
        i = (ofs + 1) >> 1;
        out->delay = i;
    }
    return ofs;
}

// Object function: counts down each character's delay, then plays the line with its pan and volume.
void CharVoiceUpdate(omObjData *obj) {
    s32 i;
    s16 id;
    u8 type;
    s32 sfx;

    for (i = 0; i < 6; i++) {
        if (CharVoicePendingTbl[i].fxNo < 0) {
            continue;
        }
        if (CharVoicePendingTbl[i].delay != 0) {
            CharVoicePendingTbl[i].delay--;
            continue;
        }
        type = CharVoicePendingTbl[i].channel;
        if (type < 4) {
            id = CharFXPlayPlayer(CharVoicePendingTbl[i].fxNo + 1, (s8)type);
        } else {
            sfx = CharVoicePendingTbl[i].fxNo + CharVoicePendingTbl[i].chr + 1;
            id = HuAudFXPlayPlayer(sfx, obj->work[0]);
            obj->work[0]++;
            if (obj->work[0] >= 4) {
                obj->work[0] = 0;
            }
        }
        if (id >= 0) {
            if (CharVoicePendingTbl[i].pan >= 0) {
                HuAudFXPanSet(id, CharVoicePendingTbl[i].pan);
            }
            if (CharVoicePendingTbl[i].vol >= 0) {
                HuAudFXVolSet(id, CharVoicePendingTbl[i].vol);
            }
        }
        CharVoicePendingTbl[i].fxNo = -1;
    }
}

// Queues a character voice line with default pan, volume and channel.
void CharVoicePlay(s32 code) {
    CharVoicePlayEx(code, -1, -1, -1);
}

// Queues a voice line with a pan.
omObjData *CharVoicePlayPan(u32 code, s16 pan) {
    return CharVoicePlayEx(code, pan, -1, -1);
}

// Queues a voice line with a pan on one player's channels.
omObjData *CharVoicePlayPanPlayer(u32 code, s16 pan, s32 channel) {
    return CharVoicePlayEx(code, pan, -1, channel);
}

// Queues a voice line with a pan, volume and player channel; -1 means default. One line can be pending per character. Returns the update object.
omObjData *CharVoicePlayEx(u32 code, s16 pan, s16 vol, s16 channel) {
    CharVoiceLine line;

    if (CharVoiceDecode(code, &line) >= 0) {
        u8 chr = line.chr;

        CharVoicePendingTbl[chr].fxNo = line.fxNo;
        CharVoicePendingTbl[chr].pan = pan;
        CharVoicePendingTbl[chr].vol = vol;
        CharVoicePendingTbl[chr].channel = channel;
        CharVoicePendingTbl[chr].chr = line.chr;
        CharVoicePendingTbl[chr].delay = line.delay;
        if (CharVoiceObj == NULL) {
            CharVoiceObj = omAddObj(32000, 0, 0, -1, CharVoiceUpdate);
            CharVoiceObj->work[0] = 0;
        }
    }
    return CharVoiceObj;
}

// Sets the minigame of a space of the Mini-Game Coaster and the numbers shown at the top. -1 means none.
void coaster_MgSet(s16 index) {
    coasterMgNo = index;
    if (index >= 0) {
        GWMgNoSet(coasterMgTbl[index].mgNo);
        coasterMgIndex = coasterMgTbl[index].index;
        coasterMgLevel = coasterMgTbl[index].level;
    } else {
        GWMgNoSet(index);
        coasterMgLevel = coasterMgIndex = -1;
    }
}

// Number of the minigame on a space of the Mini-Game Coaster.
s8 coaster_MgGet(s16 index) {
    if (index >= 0) {
        return coasterMgTbl[index].mgNo;
    }
    return -1;
}

// After a won minigame: marks its space as cleared.
void coaster_MgWinCheck(void) {
    s16 index = coasterMgNo;

    if (_CheckFlag(FLAG_COASTER_WON) != 0 && index >= 0) {
        _ClearFlag(FLAG_COASTER_WON);
        coaster_FlagSet(index + 9);
    }
}

// TRUE if the minigame of this space has been won.
s32 coaster_MgClearedCheck(void) {
    if (coasterMgNo >= 0) {
        return coaster_FlagCheck(coasterMgNo + 9);
    }
    return 1;
}

// Shows a window with a choice and returns the answer.
s16 coaster_ChoiceWinExec(s32 mess) {
    u8 port = gPlayers[0].port;
    s16 win;
    s16 choice;

    HuAudFXPlay(0);
    win = HuWinCreate(0x5F, 0x32, 0x81, 0x22, 0, 0);
    HuWinPriSet(win, 5);
    HuWinBGTPLvlSet(win, 0xDC);
    if (mess != 0) {
        HuWinMesSet(win, mess, -1, -1);
    }
    HuWinMesSpeedSet(win, 0);
    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    HuWinPadMaskSet(win, 1 << port);
    choice = HuWinChoiceWait(win, 0, 0);
    HuWinKill(win);
    HuAudFXPlay(0);
    return choice;
}

// Shows the name of the minigame, or a message.
s16 coaster_MgWinCreate(s32 mess) {
    s16 index = coasterMgNo;
    s16 win;

    HuAudFXPlay(0);
    win = HuWinCreate(0x48, 0x96, 0xAD, 0x30, 0, 0);
    HuWinPriSet(win, 5);
    HuWinBGTPLvlSet(win, 0xDC);
    HuWinStub(win);
    if (mess == 0) {
        if (index != -2) {
            HuWinInsertMesSetStrip(win, coasterMgTbl[index].mgNo + 0x3D9, 0);
        }
    } else {
        HuWinMesSet(win, mess, -1, -1);
    }
    HuWinMesSpeedSet(win, 0);
    HuAudFXPlay(0);
    return win;
}

// Turns the player to the front.
void coaster_PlayerForwardSet(void) {
    Vec pos;
    GW_PLAYER *player = BoardPlayerGet(-1);

    MBPlayerMotionSet(-1, -1, 2);
    MBVecForwardSet(&pos);
    MBVecTurnCreate(&player->player_obj->rot, &pos, &player->player_obj->rot, 8);
}
