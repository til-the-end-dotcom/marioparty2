/*
 * Board: windows with button help, using items, and the item menu. The functions for each item are
 * hooks that a board can set.
 *
 * Mario Party 3: src/overlays/ovl_80_shared_board/F5B90.c and F5E80.c.
 */
#include "common.h"
#include "game/board.h"
#include "enums.h"
#include "game/audio.h"
#include "game/window.h"
#include "engine/input.h"
#include "game/gamework_data.h"
#include "libfuncs.h"

#include "game/wipe_defs.h"

typedef struct ItemMessage {
    /* 0x00 */ char *text;
    /* 0x04 */ s16 length;
} ItemMessage; // Size 0x8

extern MBHelpWin *mbItemHelpWin;
extern MBHelpWin *mbItemHelpWinMid;
extern MBHelpWin *mbItemHelpWinLower;
extern s32 mbItemDescMesTbl[10];
extern s16 mbItemNameMesTbl[10];
extern s16 mbWarpSwapPlayer1;
extern s16 mbWarpSwapPlayer2;
extern s16 mbHelpWinNum;
extern MBHelpWin *mbItemHelpWinUpper;
extern MBHelpWin *mbItemHelpWin2;

extern ItemMessage mbHelpWinMesTblJp[]; // button help, Japanese
extern ItemMessage mbHelpWinMesTblEn[]; // button help, English
extern ItemMessage mbHelpWinMesTblFr[]; // button help, French
extern ItemMessage mbHelpWinMesTblDe[]; // button help, German
extern s32 (*mbItemExecTbl[])(void);

void sMBHelpWinClose(MBHelpWin *work);
void sMBHelpWinOpen(MBHelpWin *msg);
void MBItemWarpBlockSwap(void);
void MBItemView(void);
void MBItemDesc(void);
void MBItemSel(void);
void MBItemKSuitEnd(void);

// Open the window, sized to fit its message.
void sMBHelpWinOpen(MBHelpWin *msg) {
    ItemMessage *mess;
    s32 width;
    s32 length;

    switch (GwCommon.languageIndex) {
        case 1:
        default:
            mess = &mbHelpWinMesTblJp[msg->type];
            break;
        case 2:
            mess = &mbHelpWinMesTblEn[msg->type];
            break;
        case 3:
            mess = &mbHelpWinMesTblFr[msg->type];
            break;
        case 4:
            mess = &mbHelpWinMesTblDe[msg->type];
            break;
    }
    length = mess->length;
    width = length * 11 + 16;
    msg->winID = HuWinCreate(160 - width / 2, msg->y, width, 20, 0, 0);
    if (msg->insertMes != NULL) {
        HuWinInsertMesSet(msg->winID, (u32)msg->insertMes, 0);
    }
    HuWinPriSet(msg->winID, 5);
    HuWinBGTPLvlSet(msg->winID, 0);
    msg->mesBuf = HuMemMemoryAllocTemp(mess->length * 2 + 1);
    HuWinStrConvert(msg->mesBuf, mess->text);
    HuWinMesSpeedSet(msg->winID, 0);
    HuWinAttrChange(msg->winID, 0, WIN_ATTR_OUTLINE);
    HuWinMesSet(msg->winID, (s32)msg->mesBuf, -1, -1);
}

// Close a help window's text window but keep its help object.
void sMBHelpWinClose(MBHelpWin *work) {
    HuWinKill(work->winID);
    HuMemMemoryFreeTemp(work->mesBuf);
    work->winID = -1;
}

// Object update: keeps the window open, but closes it during a pause if the window asks for that.
void sMBHelpWinMain(omObjData *obj) {
    MBHelpWin *work;

    work = (MBHelpWin *)obj->data;
    if ((work->hideF == 1) && (omAllPauseF != 0)) {
        if (work->winID >= 0) {
            sMBHelpWinClose(work);
        }
    } else if (work->winID < 0) {
        sMBHelpWinOpen(work);
    }
}

const char mbHelpStrJaHitBlock[] = "\x83\xBF\x81\x63\x83\x74\x81\x4B\x83\x8D\x83\x62\x83\x4E"; // α…フ゜ロック
const char mbHelpStrJaProceed[] = "\x83\xBF\x81\x63\x82\xB7\x82\xB7\x82\xDE"; // α…すすむ
const char mbHelpStrJaLastItem[] = "\x87\x88\x81\x63\x82\xDC\x82\xA6\x82\xCC\x83\x41\x83\x43\x83\x65\x83\x80"; // ㊧…まえのアイテム
const char mbHelpStrJaNextItem[] = "\x87\x89\x81\x63\x82\xC2\x82\xAB\x81\x4A\x82\xCC\x83\x41\x83\x43\x83\x65\x83\x80"; // ㊨…つき゛のアイテム
const char mbHelpStrJaExplain[] = "\x87\x85\x81\x63\x82\xB9\x82\xC2\x82\xDF\x82\xA2"; // ㊤…せつめい
const char mbHelpStrJaUse[] = "\x83\xBF\x81\x63\x82\xC2\x82\xA9\x82\xA4"; // α…つかう
const char mbHelpStrJaItem[] = "\x83\xC0\x81\x63\x83\x41\x83\x43\x83\x65\x83\x80"; // β…アイテム
const char mbHelpStrJaContinue[] = "\x89\x45\x81\x63\x83\x50\x81\x4A\x81\x5B\x83\x80\x82\xC9\x82\xE0\x82\xC6\x81\x4A\x82\xE9"; // 右…ケ゛ームにもと゛る
const char mbHelpStrJaBoard[] = "\x83\xA4\x81\x63\x82\xB9\x81\x4A\x82\xF1\x82\xBD\x82\xA2"; // Ζ…せ゛んたい
const char mbHelpStrJaChangeControls[] = "\x83\xBF\x81\x63\x82\xBB\x82\xA4\x82\xB3\x82\xCC\x82\xAB\x82\xE8\x82\xA9\x82\xA6"; // α…そうさのきりかえ
const char mbHelpStrJaControls[] = "\x83\xBF\x81\x63\x82\xBB\x82\xA4\x82\xB3\x82\xF0\x82\xAB\x82\xE8\x82\xA9\x82\xA6\x82\xE9"; // α…そうさをきりかえる
const char mbHelpStrJaPrevScreen[] = "\x83\xC0\x81\x63\x82\xDC\x82\xA6\x82\xCC\x82\xA9\x81\x4A\x82\xDF\x82\xF1\x82\xC9\x82\xE0\x82\xC6\x81\x4A\x82\xE9"; // β…まえのか゛めんにもと゛る
const char mbHelpStrJaQuit[] = "\x83\xC0\x81\x63\x83\x50\x81\x4A\x81\x5B\x83\x80\x82\xF0\x82\xE2\x82\xDF\x82\xE9"; // β…ケ゛ームをやめる
const char mbHelpStrJaMovesLeft[] = "\x81\x6D\x82\xCC\x82\xB1\x82\xE8\x87\x40\x83\x7D\x83\x58\x81\x6E"; // ［のこり①マス］
const char mbHelpStrJaStartContinue[] = "\x8E\x6E\x81\x63\x83\x50\x81\x4A\x81\x5B\x83\x80\x82\xC9\x82\xE0\x82\xC6\x81\x4A\x82\xE9"; // 始…ケ゛ームにもと゛る
const char mbHelpStrJaBack[] = "\x83\xC0\x81\x63\x82\xE0\x82\xC6\x81\x4A\x82\xE9"; // β…もと゛る
const char mbHelpStrJaMap[] = "\x89\x45\x81\x63\x83\x7D\x83\x62\x83\x74\x81\x4B"; // 右…マッフ゜
const char mbHelpStrJaDice[] = "\x83\xBF\x81\x63\x83\x54\x83\x43\x83\x52\x83\x8D"; // α…サイコロ
const char mbHelpStrJaDecide[] = "\x83\xBF\x81\x63\x82\xAF\x82\xC1\x82\xC4\x82\xA2"; // α…けってい
const char mbHelpStrJaSelect[] = "\x81\xA7\x81\x63\x82\xA6\x82\xE7\x82\xD3\x81\x4A"; // 〒…えらふ゛
const char mbHelpStrEnHitBlock[] = "\x83\xBF\x81\x63\x82\x67\x82\x89\x82\x94\x81\x40\x82\x61\x82\x8C\x82\x8F\x82\x83\x82\x8B"; // α…Ｈｉｔ　Ｂｌｏｃｋ
const char mbHelpStrEnProceed[] = "\x83\xBF\x81\x63\x82\x6F\x82\x92\x82\x8F\x82\x83\x82\x85\x82\x85\x82\x84"; // α…Ｐｒｏｃｅｅｄ
const char mbHelpStrEnLastItem[] = "\x87\x88\x81\x63\x82\x6B\x82\x81\x82\x93\x82\x94\x81\x40\x82\x68\x82\x94\x82\x85\x82\x8D"; // ㊧…Ｌａｓｔ　Ｉｔｅｍ
const char mbHelpStrEnNextItem[] = "\x87\x89\x81\x63\x82\x6D\x82\x85\x82\x98\x82\x94\x81\x40\x82\x68\x82\x94\x82\x85\x82\x8D"; // ㊨…Ｎｅｘｔ　Ｉｔｅｍ
const char mbHelpStrEnExplanation[] = "\x87\x85\x81\x63\x82\x64\x82\x98\x82\x90\x82\x8C\x82\x81\x82\x8E\x82\x81\x82\x94\x82\x89\x82\x8F\x82\x8E"; // ㊤…Ｅｘｐｌａｎａｔｉｏｎ
const char mbHelpStrEnUse[] = "\x83\xBF\x81\x63\x82\x74\x82\x93\x82\x85"; // α…Ｕｓｅ
const char mbHelpStrEnItem[] = "\x83\xC0\x81\x63\x82\x68\x82\x94\x82\x85\x82\x8D"; // β…Ｉｔｅｍ
const char mbHelpStrEnContinue[] = "\x89\x45\x81\x63\x82\x62\x82\x8F\x82\x8E\x82\x94\x82\x89\x82\x8E\x82\x95\x82\x85"; // 右…Ｃｏｎｔｉｎｕｅ
const char mbHelpStrEnBoard[] = "\x83\xA4\x81\x63\x82\x61\x82\x8F\x82\x81\x82\x92\x82\x84"; // Ζ…Ｂｏａｒｄ
const char mbHelpStrEnControlSettings[] = "\x83\xBF\x81\x63\x82\x62\x82\x8F\x82\x8E\x82\x94\x82\x92\x82\x8F\x82\x8C\x81\x40\x82\x72\x82\x85\x82\x94\x82\x94\x82\x89\x82\x8E\x82\x87\x82\x93"; // α…Ｃｏｎｔｒｏｌ　Ｓｅｔｔｉｎｇｓ
const char mbHelpStrEnQuit[] = "\x83\xC0\x81\x63\x82\x70\x82\x95\x82\x89\x82\x94"; // β…Ｑｕｉｔ
const char mbHelpStrEnMovesLeft[] = "\x87\x40\x81\x40\x82\x6C\x82\x8F\x82\x96\x82\x85\x82\x93\x81\x40\x82\x6B\x82\x85\x82\x86\x82\x94"; // ①　Ｍｏｖｅｓ　Ｌｅｆｔ
const char mbHelpStrEnContinueStart[] = "\x8E\x6E\x81\x63\x82\x62\x82\x8F\x82\x8E\x82\x94\x82\x89\x82\x8E\x82\x95\x82\x85"; // 始…Ｃｏｎｔｉｎｕｅ
const char mbHelpStrEnBack[] = "\x83\xC0\x81\x63\x82\x61\x82\x81\x82\x83\x82\x8B"; // β…Ｂａｃｋ
const char mbHelpStrEnMap[] = "\x89\x45\x81\x63\x82\x6C\x82\x81\x82\x90"; // 右…Ｍａｐ
const char mbHelpStrEnHitDiceBlock[] = "\x83\xBF\x81\x63\x82\x67\x82\x89\x82\x94\x81\x40\x82\x63\x82\x89\x82\x83\x82\x85\x81\x40\x82\x61\x82\x8C\x82\x8F\x82\x83\x82\x8B"; // α…Ｈｉｔ　Ｄｉｃｅ　Ｂｌｏｃｋ
const char mbHelpStrEnDecide[] = "\x83\xBF\x81\x63\x82\x63\x82\x85\x82\x83\x82\x89\x82\x84\x82\x85"; // α…Ｄｅｃｉｄｅ
const char mbHelpStrEnSelect[] = "\x81\xA7\x81\x63\x82\x72\x82\x85\x82\x8C\x82\x85\x82\x83\x82\x94"; // 〒…Ｓｅｌｅｃｔ
const char mbHelpStrFrPlanGeneral[] = "\x89\x45\x81\x40\x82\x6F\x82\x8C\x82\x81\x82\x8E\x81\x40\x82\x66\x82\x85\x82\x8E\x82\x85\x82\x92\x82\x81\x82\x8C"; // 右　Ｐｌａｎ　Ｇｅｎｅｒａｌ
const char mbHelpStrFrReglages[] = "\x83\xBF\x81\x40\x82\x71\x82\x85\x82\x87\x82\x8C\x82\x81\x82\x87\x82\x85\x82\x93"; // α　Ｒｅｇｌａｇｅｓ
const char mbHelpStrNone[] = "";
const char mbHelpStrFrCases[] = "\x87\x40\x81\x40\x82\x62\x82\x81\x82\x93\x82\x85\x82\x93"; // ①　Ｃａｓｅｓ
const char mbHelpStrFrRetourStart[] = "\x8E\x6E\x81\x40\x82\x71\x82\x85\x82\x94\x82\x8F\x82\x95\x82\x92"; // 始　Ｒｅｔｏｕｒ
const char mbHelpStrFrRetour[] = "\x83\xC0\x81\x40\x82\x71\x82\x85\x82\x94\x82\x8F\x82\x95\x82\x92"; // β　Ｒｅｔｏｕｒ
const char mbHelpStrFrCarte[] = "\x83\xC0\x81\x40\x82\x62\x82\x81\x82\x92\x82\x94\x82\x85"; // β　Ｃａｒｔｅ
const char mbHelpStrFrBloc[] = "\x83\xBF\x81\x40\x82\x61\x82\x8C\x82\x8F\x82\x83"; // α　Ｂｌｏｃ
const char mbHelpStrFrChoix[] = "\x81\xA7\x81\x40\x82\x62\x82\x88\x82\x8F\x82\x89\x82\x98"; // 〒　Ｃｈｏｉｘ
const char mbHelpStrDeUebersicht[] = "\x89\x45\x81\x40\x82\xD3\x82\x82\x82\x85\x82\x92\x82\x93\x82\x89\x82\x83\x82\x88\x82\x94"; // 右　ふｂｅｒｓｉｃｈｔ
const char mbHelpStrDeEinstellungen[] = "\x83\xBF\x81\x40\x82\x64\x82\x89\x82\x8E\x82\x93\x82\x94\x82\x85\x82\x8C\x82\x8C\x82\x95\x82\x8E\x82\x87\x82\x85\x82\x8E"; // α　Ｅｉｎｓｔｅｌｌｕｎｇｅｎ
const char mbHelpStrDeMoves[] = "\x87\x40\x81\x40\x82\x6C\x82\x8F\x82\x96\x82\x85\x82\x93"; // ①　Ｍｏｖｅｓ
const char mbHelpStrDeZurueckZumSpielStart[] = "\x8E\x6E\x81\x40\x82\x79\x82\x95\x82\x92\x83\x74\x82\x83\x82\x8B\x81\x40\x82\x9A\x82\x95\x82\x8D\x81\x40\x82\x72\x82\x90\x82\x89\x82\x85\x82\x8C"; // 始　Ｚｕｒフｃｋ　ｚｕｍ　Ｓｐｉｅｌ
const char mbHelpStrDeZurueck[] = "\x83\xC0\x81\x40\x82\x79\x82\x95\x82\x92\x83\x74\x82\x83\x82\x8B"; // β　Ｚｕｒフｃｋ
const char mbHelpStrDeKarte[] = "\x83\xC0\x81\x40\x82\x6A\x82\x81\x82\x92\x82\x94\x82\x85"; // β　Ｋａｒｔｅ
const char mbHelpStrDeWuerfeln[] = "\x83\xBF\x81\x40\x82\x76\x83\x74\x82\x92\x82\x86\x82\x85\x82\x8C\x82\x8E"; // α　Ｗフｒｆｅｌｎ
const char mbHelpStrDeWaehlen[] = "\x81\xA7\x81\x40\x82\x76\x83\x49\x82\x88\x82\x8C\x82\x85\x82\x8E"; // 〒　Ｗオｈｌｅｎ

// Make a help window. Type picks the message, y its height on screen.
MBHelpWin *MBHelpWinCreate(s16 type, s16 y, u8 hideable) {
    MBHelpWin *help;
    char *str;
    omObjData *obj;

    if (GwSystem.current_player_index == 4) {
        return NULL;
    }
    help = HuMemMemoryAllocTemp(sizeof(MBHelpWin));
    if (help != NULL) {
        help->type = type;
        help->y = y;
        help->hideF = hideable;
        obj = omAddObj(0x100, 0, 0, -1, sMBHelpWinMain);
        help->obj = obj;
        obj->data = help;
        omSetStatBit(help->obj, OM_STAT_NO_ALL_PAUSE);
        help->winID = -1;
        if (type != 6) {
            help->insertMes = NULL;
        } else {
            str = HuMemMemoryAllocTemp(8);
            help->insertMes = str;
            sprintf(str, "\x03%2d\x08", mbHelpWinNum);
            return help;
        }
    }
    return help;
}

// Delete a help window: its object, its text window and its number text, then the work memory.
void MBHelpWinKill(MBHelpWin *work) {
    if (work != NULL) {
        work->obj->data = NULL;
        omDelObj(work->obj);
        if (work->winID >= 0) {
            HuWinKill(work->winID);
            HuMemMemoryFreeTemp(work->mesBuf);
            if (work->insertMes != NULL) {
                HuMemMemoryFreeTemp(work->insertMes);
            }
        }
        HuMemMemoryFreeTemp(work);
    }
}

// Forget the two players of the Warp Block swap.
void MBItemWarpBlockSwapInit(void) {
    mbWarpSwapPlayer1 = -1;
    mbWarpSwapPlayer2 = -1;
}

// TRUE if the two numbers are different.
s32 MBPlayerNoDiffCheck(s16 player1, s16 player2) {
    return player1 != player2;
}

// Remember the two players to swap, putting the current player first.
void sMBItemWarpBlockSwapSet(s16 playerNo1, s16 playerNo2) {
    if (playerNo2 == GetCurrentPlayerIndex()) {
        mbWarpSwapPlayer1 = playerNo2;
        mbWarpSwapPlayer2 = playerNo1;
        return;
    }
    mbWarpSwapPlayer1 = playerNo1;
    mbWarpSwapPlayer2 = playerNo2;
}

// Picks another player at random for the Warp Block and remembers the pair.
s32 sMBItemWarpBlockRivalGet(void) {
    s16 order[4];
    GW_PLAYER *player = BoardPlayerGet(-1);
    s32 i;
    s32 a;
    s32 b;
    s16 temp;

    for (i = 0; i < 4; i++) {
        order[i] = i;
    }
    for (i = 0; i < 30; i++) {
        a = rand8() & 3;
        b = rand8() & 3;
        temp = order[a];
        order[a] = order[b];
        order[b] = temp;
    }
    for (i = 0; i < 4; i++) {
        a = order[i];
        if (player->turn != a && MBPlayerNoDiffCheck(player->turn, a) != 0) {
            break;
        }
    }
    if (i == 4) {
        return 0;
    }
    sMBItemWarpBlockSwapSet(player->turn, a);
    return 1;
}

// The two players shrink into warp blocks and come out at each other's spaces.
void MBItemWarpBlockSwap(void) {
    GW_PLAYER *player1;
    GW_PLAYER *player2;
    GW_PLAYER *player;
    Object *obj1;
    Object *obj2;
    Object *warp;
    Vec *pos;
    f32 camSpeed;
    f32 zoom;
    f32 rise;
    f32 shrink;
    s32 i;
    char name1[16];
    char name2[16];

    MBCameraFocusModeSet(0);
    player1 = BoardPlayerGet(mbWarpSwapPlayer1);
    player2 = BoardPlayerGet(mbWarpSwapPlayer2);
    player1->flags |= PLAYER_UNK_04;
    player2->flags |= PLAYER_UNK_04;
    obj1 = player1->player_obj;
    obj2 = player2->player_obj;
    HuAudFXPlay(0x32E);
    warp = MBModelCreate(0x1B, NULL);
    MBMotionSet(warp, -1, 0);
    HuVecCopy3F(&warp->coords, &obj1->coords);

    for (i = 0; i < 15; i++) {
        rise = (f32)i / 15.0f;
        shrink = 1.0f - rise;
        rise += 1.0f;
        obj1->scale.x = shrink;
        obj1->scale.y = rise;
        obj1->scale.z = shrink;
        obj1->velocity.x += 6.0f;
        HuPrcVSleep();
    }

    obj1->scale.x = 0.0f;
    obj1->scale.y = 0.0f;
    obj1->scale.z = 0.0f;
    HuPrcVSleep();
    obj1->flags &= ~2;
    MBModelDispOff(obj1);
    MBModelKill(warp);
    HuAudFXPlay(0x32E);
    warp = MBModelCreate(0x1B, NULL);
    MBMotionSet(warp, -1, 0);
    HuVecCopy3F(&warp->coords, &obj2->coords);

    for (i = 0; i < 15; i++) {
        rise = (f32)i / 15.0f;
        shrink = 1.0f - rise;
        rise += 1.0f;
        obj2->scale.x = shrink;
        obj2->scale.y = rise;
        obj2->scale.z = shrink;
        obj2->velocity.x += 6.0f;
        HuPrcVSleep();
    }

    player = player1;
    MBModelKill(warp);
    MBPlayerMasuSwap(mbWarpSwapPlayer1, mbWarpSwapPlayer2);
    MBPlayerPosMasuSet(mbWarpSwapPlayer1, MBMasuLinkMasuIdGet(player->cur_chain_index, player1->cur_space_index));
    MBPlayerPosMasuSet(mbWarpSwapPlayer2, MBMasuLinkMasuIdGet(player2->cur_chain_index, player2->cur_space_index));
    HuAudFXPlay(0x32E);
    warp = MBModelCreate(0x1B, NULL);
    MBMotionSet(warp, -1, 0);
    HuVecCopy3F(&warp->coords, &obj2->coords);

    for (i = 14; i >= 0; i--) {
        rise = (f32)i / 15.0f;
        shrink = 1.0f - rise;
        rise += 1.0f;
        obj2->scale.x = shrink;
        obj2->scale.y = rise;
        obj2->scale.z = shrink;
        obj2->velocity.x -= 6.0f;
        HuPrcVSleep();
    }

    MBModelKill(warp);
    MBPlayerVibrate(mbWarpSwapPlayer2, 3);
    InitFadeOut(WIPE_MASK26, 16);
    HuPrcSleep(16);
    pos = &obj1->coords;
    MBBackDecodeStop();
    MBBackDecodeStart();
    camSpeed = MBCameraSpeedGet();
    MBCameraSpeedSet(-1.0f);
    zoom = MBCameraScrollDivGet();
    MBCameraScrollDivSet(1.0f);
    MBBackDecodeFast();
    MBCameraPos3DSet(pos);
    HuPrcVSleep();
    MBBackDecodeSlow();
    MBCameraScrollDivSet(zoom);
    MBCameraSpeedSet(camSpeed);
    MBPlayerPosFixSet(0, 1);
    MBPlayerPosFixSet(1, 1);
    MBPlayerPosFixSet(2, 1);
    MBPlayerPosFixSet(3, 1);
    InitFadeIn(WIPE_MASK26, 16);
    HuPrcSleep(16);
    HuAudFXPlay(0x32E);
    obj1->flags |= 2;
    MBModelDispOn(obj1);
    warp = MBModelCreate(0x1B, NULL);
    MBMotionSet(warp, -1, 0);
    HuVecCopy3F(&warp->coords, pos);

    for (i = 14; i >= 0; i--) {
        rise = (f32)i / 15.0f;
        shrink = 1.0f - rise;
        rise += 1.0f;
        obj1->scale.x = shrink;
        obj1->scale.y = rise;
        obj1->scale.z = shrink;
        obj1->velocity.x -= 6.0f;
        HuPrcVSleep();
    }

    MBModelKill(warp);
    player->flags &= ~PLAYER_UNK_04;
    player2->flags &= ~PLAYER_UNK_04;

    if (mbWarpSwapPlayer1 != GetCurrentPlayerIndex()) {
        HuPrcSleep(15);
        InitFadeOut(WIPE_MASK26, 16);
        HuPrcSleep(16);
        MBBackDecodeStop();
        MBBackDecodeStart();
        camSpeed = MBCameraSpeedGet();
        MBCameraSpeedSet(-1.0f);
        zoom = MBCameraScrollDivGet();
        MBCameraScrollDivSet(1.0f);
        MBBackDecodeFast();
        MBCameraPos3DSet(&BoardPlayerGet(CUR_PLAYER)->player_obj->coords);
        HuPrcVSleep();
        MBBackDecodeSlow();
        MBCameraScrollDivSet(zoom);
        MBCameraSpeedSet(camSpeed);
        InitFadeIn(WIPE_MASK26, 16);
        HuPrcSleep(16);
    }

    HuPrcSleep(15);
    name1[0] = 0x18;
    name1[1] = gPlayers[mbWarpSwapPlayer1].character;
    name1[2] = 0;
    name2[0] = 0x18;
    name2[1] = gPlayers[mbWarpSwapPlayer2].character;
    name2[2] = 0;
    MBDlgWinInsertCreate(-1, 0x1E5, (s32)name1, (s32)name2, 0, 0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    MBCameraFocusModeSet(1);
    MBItemWarpBlockSwapInit();
    omDelPrcObj(NULL);
}

// Run the Warp Block swap as a child process and wait for it to end.
void MBItemWarpBlockSwapCreate(void) {
    Process *proc;

    proc = HuPrcCurrentGet();
    HuPrcChildLink(proc, omAddPrcObj(MBItemWarpBlockSwap, 0x1003, 0, 0));
    HuPrcChildWatch();
}

// The first player of the recorded Warp Block swap.
s16 MBItemWarpBlockSwapPlayerGet(void) {
    return mbWarpSwapPlayer1;
}

// Set one of the board-supplied functions that items call.
void MBItemHookSet(s32 idx, void (*func)()) {
    MBItemSubFunctions[idx] = func;
}

// Used with no item: shows a message with the player's name.
s32 MBItemNullExec(void) {
    char name[16];

    name[0] = 0x18;
    name[1] = gPlayers[GwSystem.current_player_index].character;
    name[2] = 0;
    MBDlgWinInsertCreate(-1, 0x1EB, (s32)name, 0, 0, 0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    return 1;
}

// Use a Mushroom: two dice blocks for this turn.
s32 MBItemKinokoExec(void) {
    MBDiceBlockKill(GwSystem.current_player_index);
    MBItemSubFunctions[MB_ITEM_HOOK_EAT]();
    gPlayers[GwSystem.current_player_index].item = ITEM_NONE;
    MBDiceNumSet(GwSystem.current_player_index, 2);
    MBPlayerVibrate(-1, 2);
    MBDiceBlockCreate(GwSystem.current_player_index);
    HuPrcSleep(15);
    return 1;
}

// Use the Skeleton Key: only shows a message, the key works at a gate.
s32 MBItemKeymanExec(void) {
    MBDlgWinExec(9, 0x1DF);
    return 1;
}

// Use the Plunder Chest: runs the board's hook for it.
s32 MBItemRobBoxExec(void) {
    MBItemSubFunctions[MB_ITEM_HOOK_ROB_BOX]();
    return 1;
}

// Use the Bowser Bomb: only shows a message, it goes off by itself.
s32 MBItemKoopaBombExec(void) {
    MBDlgResultWinExec(0x1E4);
    return 1;
}

// Duel Glove: run a duel against another player.
s32 MBItemKettouExec(void) {
    MBItemSubFunctions[MB_ITEM_HOOK_BELL]();
    gPlayers[GwSystem.current_player_index].item = ITEM_NONE;
    mbBoardData.duelRivalMask = ~(1 << GetCurrentPlayerIndex());
    mbBoardData.duelPlayerMask = 1 << GetCurrentPlayerIndex();
    if (MBKettouExec(BoardPlayerGet(-1)) != 0) {
        MBGameModeWarpSet();
        omAllResume();
        HuPrcSleep(-1);
    }
    return 1;
}

// Use a Warp Block: removes it, sets the game mode for the swap and runs the board's hook.
s32 MBItemWarpBlockExec(void) {
    gPlayers[GwSystem.current_player_index].item = ITEM_NONE;
    MBGameModeWarpSet();
    MBItemSubFunctions[MB_ITEM_HOOK_WARP_BLOCK]();
    return 1;
}

// Use a Golden Mushroom: three dice blocks for this turn.
s32 MBItemSKinokoExec(void) {
    MBDiceBlockKill(GwSystem.current_player_index);
    MBItemSubFunctions[MB_ITEM_HOOK_EAT]();
    gPlayers[GwSystem.current_player_index].item = ITEM_NONE;
    MBDiceNumSet(GwSystem.current_player_index, 3);
    MBPlayerVibrate(-1, 3);
    MBDiceBlockCreate(GwSystem.current_player_index);
    HuPrcSleep(15);
    return 1;
}

// Use the Boo Bell: hides the item list and runs the board's hook.
s32 MBItemTereBellExec(void) {
    GW_PLAYER *player = BoardPlayerGet(-1);

    MBItemSubFunctions[MB_ITEM_HOOK_BELL]();
    MBMasuCurSet(MBMasuLinkMasuIdGet(player->cur_chain_index, player->cur_space_index));
    MBStatusDispMoveSet(0x19);
    while (MBStatusMoveCheck() != 0) {
        HuPrcVSleep();
    }
    MBStatusItemDispSetAll(0);
    MBStatusDispMoveSet(0x1A);
    while (MBStatusMoveCheck() != 0) {
        HuPrcVSleep();
    }
    MBItemSubFunctions[MB_ITEM_HOOK_TERESA]();
    gPlayers[GwSystem.current_player_index].item = ITEM_NONE;
    return 1;
}

// Use the Bowser Suit: run the mushroom and suit-on hooks and mark the turn as a suit turn.
s32 MBItemKSuitExec(void) {
    MBItemSubFunctions[MB_ITEM_HOOK_EAT]();
    MBItemSubFunctions[MB_ITEM_HOOK_KSUIT_START]();
    gPlayers[GwSystem.current_player_index].turn_status = 1;
    gPlayers[GwSystem.current_player_index].item = ITEM_NONE;
    return 1;
}

// Use the Magic Lamp: removes it, sets the game mode and runs the board's hook.
s32 MBItemMajinLampExec(void) {
    gPlayers[GwSystem.current_player_index].item = ITEM_NONE;
    MBGameModeWarpSet();
    MBItemSubFunctions[MB_ITEM_HOOK_MAJIN_LAMP]();
    return 1;
}

// Make the five button help lines of the item menu.
void MBItemHelpCreate(void) {
    mbItemHelpWinUpper = MBHelpWinCreate(0xE, 0x92, 0);
    mbItemHelpWin = MBHelpWinCreate(4, 0xA0, 0);
    mbItemHelpWinMid = MBHelpWinCreate(3, 0xAE, 0);
    mbItemHelpWinLower = MBHelpWinCreate(0xB, 0xBC, 0);
    mbItemHelpWin2 = MBHelpWinCreate(0xF, 0xCA, 0);
}

// Delete the item menu's help lines, if they exist.
void sMBItemHelpKill(void) {
    if (mbItemHelpWinUpper != NULL) {
        MBHelpWinKill(mbItemHelpWinUpper);
        MBHelpWinKill(mbItemHelpWin);
        MBHelpWinKill(mbItemHelpWinMid);
        MBHelpWinKill(mbItemHelpWinLower);
        MBHelpWinKill(mbItemHelpWin2);
        mbItemHelpWinUpper = NULL;
    }
}

// The item menu: A uses the item, B leaves, the other buttons open the item description and the maps.
void MBItemSel(void) {
    s32 playerNo = (s32)HuPrcCurrentGet()->user_data;
    s32 padNo = gPlayers[playerNo].port;

    MBStatusDispMoveSet(0x19);
    while (MBStatusMoveCheck() != 0) {
        HuPrcVSleep();
    }
    MBStatusItemDispSetAll(1);
    MBStatusDispMoveSet(0x1A);
    while (MBStatusMoveCheck() != 0) {
        HuPrcVSleep();
    }
    MBItemHelpCreate();
    while (1) {
        if ((ContBtnDown[padNo] & A_BUTTON) || MBPlayerComCheck(playerNo) != 0) {
            sMBItemHelpKill();
            if ((*mbItemExecTbl[gPlayers[playerNo].item])() != 0) {
                break;
            }
            MBItemHelpCreate();
        }
        if (ContBtnDown[padNo] & B_BUTTON) {
            break;
        }
        if (ContBtnDown[padNo] & U_CBUTTONS) {
            sMBItemHelpKill();
            MBItemDescExec(playerNo);
            MBItemHelpCreate();
        }
        if (ContBtnDown[padNo] & R_TRIG) {
            sMBItemHelpKill();
            MBMapScrollExec(padNo);
            MBItemHelpCreate();
            HuWinPauseF = 1;
            omAllPause();
        }
        if (ContBtnDown[padNo] & Z_TRIG) {
            sMBItemHelpKill();
            MBMapFullExec(padNo);
            MBItemHelpCreate();
            HuWinPauseF = 1;
            omAllPause();
        }
        HuPrcVSleep();
    }
    sMBItemHelpKill();
    if (MBStatusItemDispGet(0) != 0) {
        MBStatusDispMoveSet(0x19);
        while (MBStatusMoveCheck() != 0) {
            HuPrcVSleep();
        }
        MBStatusItemDispSetAll(0);
        MBStatusDispMoveSet(0x1A);
        while (MBStatusMoveCheck() != 0) {
            HuPrcVSleep();
        }
    }
    omDelPrcObj(NULL);
}

// Opens the item menu for a player and waits. A computer player uses their item at once.
void MBItemSelExec(s32 playerNo) {
    Process *current;
    Process *process;

    MBDiceBlockHide(playerNo);
    HuWinPauseF = 1;
    omAllPause();
    MBBackAnimStop();
    current = HuPrcCurrentGet();
    process = omAddPrcObj(MBItemSel, 0x1005, 0x1000, 0);
    process->user_data = (void *)playerNo;
    omPrcSetStatBit(process, OM_STAT_NO_ALL_PAUSE);
    HuPrcChildLink(current, process);
    HuPrcChildWatch();
    MBBackAnimStart();
    omAllResume();
    HuWinPauseF = 0;
    MBDiceBlockShow(playerNo);
    MBHelpBoardCreate();
}

// Show a player's items until B is pressed. C-up opens the descriptions.
void MBItemView(void) {
    s32 playerNo;
    s32 padNo;

    playerNo = (s32)HuPrcCurrentGet()->user_data;
    padNo = gPlayers[playerNo].port;
    MBStatusDispMoveSet(0x19);
    while (MBStatusMoveCheck() != 0) {
        HuPrcVSleep();
    }
    MBStatusItemDispSetAll(1);
    MBStatusDispMoveSet(0x1A);
    while (MBStatusMoveCheck() != 0) {
        HuPrcVSleep();
    }
    mbItemHelpWin = MBHelpWinCreate(4, 0xA0, 0);
    mbItemHelpWin2 = MBHelpWinCreate(0xF, 0xAE, 0);
    while (1) {
        if (ContBtnDown[padNo] & B_BUTTON) {
            break;
        }
        if (ContBtnDown[padNo] & U_CBUTTONS) {
            MBHelpWinKill(mbItemHelpWin);
            MBHelpWinKill(mbItemHelpWin2);
            MBItemDescExec(playerNo);
            mbItemHelpWin = MBHelpWinCreate(4, 0xA0, 0);
            mbItemHelpWin2 = MBHelpWinCreate(0xF, 0xAE, 0);
        }
        HuPrcVSleep();
    }

    MBHelpWinKill(mbItemHelpWin);
    MBHelpWinKill(mbItemHelpWin2);
    MBStatusDispMoveSet(0x19);
    while (MBStatusMoveCheck() != 0) {
        HuPrcVSleep();
    }
    MBStatusItemDispSetAll(0);
    MBStatusDispMoveSet(0x1A);
    while (MBStatusMoveCheck() != 0) {
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

// Show a player their items, without using any.
void MBItemViewExec(s32 playerNo) {
    Process* parent;
    Process* proc;

    HuWinPauseF = 1;
    omAllPause();
    parent = HuPrcCurrentGet();
    proc = omAddPrcObj(MBItemView, 0x1005, 0, 0);
    proc->user_data = (void*)playerNo;
    omPrcSetStatBit(proc, OM_STAT_NO_ALL_PAUSE);
    HuPrcChildLink(parent, proc);
    HuPrcChildWatch();
    omAllResume();
    HuWinPauseF = 0;
}

// Item description window; C left and right page through all items.
void MBItemDesc(void) {
    s16 size[2];
    s16 win;
    s32 playerNo;
    s8 itemID;
    s32 savedItemID;
    s32 padNo;

    playerNo = (s32)(HuPrcCurrentGet()->user_data);
    padNo = gPlayers[playerNo].port;
    savedItemID = 0;

    itemID = gPlayers[playerNo].item;
    if (itemID != -1) {
        savedItemID = itemID;
    }

    HuWinMesRangeSizeGet(size, 506, 516);
    win = HuWinPortraitCreate(mbItemNameMesTbl[savedItemID], 0xA0 - (size[0] / 2), 0x3C, size[0], size[1], 0);
    HuWinBGColSet(win, 0, 0x78, 0);
    HuWinMesSet(win, mbItemDescMesTbl[savedItemID], -1, -1);
    HuWinPortraitOpen(win);
    mbItemHelpWin = MBHelpWinCreate(0x10, 0xA0, 0);
    mbItemHelpWinMid = MBHelpWinCreate(0x11, 0xAE, 0);
    mbItemHelpWinLower = MBHelpWinCreate(4, 0xBC, 0);

    while (1) {
        if ((ContBtnDown[padNo] & B_BUTTON)) {
            break;
        }
        if (ContBtnRep[padNo] & R_CBUTTONS) {
            savedItemID++;
            savedItemID %= 10;
            HuWinMesClear(win);
            HuWinMesSet(win, mbItemDescMesTbl[savedItemID], -1, -1);
            HuWinPortraitChange(win, mbItemNameMesTbl[savedItemID]);
        }
        if (ContBtnRep[padNo] & L_CBUTTONS) {
            savedItemID -= 1;
            if (savedItemID < 0) {
                savedItemID = 9;
            }
            HuWinMesClear(win);
            HuWinMesSet(win, mbItemDescMesTbl[savedItemID], -1, -1);
            HuWinPortraitChange(win, mbItemNameMesTbl[savedItemID]);
        }
        HuPrcVSleep();
    }

    MBHelpWinKill(mbItemHelpWin);
    MBHelpWinKill(mbItemHelpWinMid);
    MBHelpWinKill(mbItemHelpWinLower);
    HuWinPortraitClose(win, 0);
    HuWinKill(win);
    omDelPrcObj(NULL);
}

// Run the item description screen for a player as a child process and wait for it.
void MBItemDescExec(s32 playerNo) {
    Process* parent;
    Process* proc;

    parent = HuPrcCurrentGet();
    proc = omAddPrcObj(MBItemDesc, 0x1005, 0, 0);
    proc->user_data = (void*)playerNo;
    omPrcSetStatBit(proc, OM_STAT_NO_ALL_PAUSE);
    HuPrcChildLink(parent, proc);
    HuPrcChildWatch();
}

// With the Koopa suit on, take up to 20 coins from each player on the same space.
void MBItemKSuitWalkExec(void) {
    s8 others[4];
    Vec camera;
    char name1[16];
    char coinText[16];
    char name2[16];
    s32 playerNo = GwSystem.current_player_index;
    GW_PLAYER *player = BoardPlayerGet(-1);
    s32 diceShown;
    s32 count;
    s32 total;
    s32 coins;
    s32 loss;
    s32 i;

    if (gPlayers[playerNo].turn_status != 0) {
        count = 0;
        for (i = 0; i < 4; i++) {
            if (i != playerNo && MBMasuLinkMasuIdGet(gPlayers[playerNo].cur_chain_index, gPlayers[playerNo].cur_space_index) == MBMasuLinkMasuIdGet(gPlayers[i].cur_chain_index, gPlayers[i].cur_space_index)) {
                others[count] = i;
                count++;
            }
        }
        if (count != 0) {
            diceShown = MBDiceNumberKill(playerNo);
            MBKSuitMotionSet(-1, 2);
            MBVecForwardSet(&camera);
            MBVecTurnCreate(&player->player_obj->rot, &camera, &player->player_obj->rot, 8);
            HuPrcSleep(8);
            total = 0;
            for (i = 0; i < count; i++) {
                if (gPlayers[others[i]].coins != 0) {
                    if (gPlayers[others[i]].coins < 20) {
                        coins = gPlayers[others[i]].coins;
                    } else {
                        coins = 20;
                    }
                    name1[0] = 0x18;
                    name1[1] = gPlayers[others[i]].character;
                    name1[2] = 0;
                    sprintf(coinText, "%2d", coins);
                    name2[0] = 0x18;
                    name2[1] = gPlayers[playerNo].character;
                    name2[2] = 0;
                    MBDlgWinInsertCreate(-1, 0x1E7, (s32)name1, (s32)coinText, (s32)name2, 0, 0);
                    MBDlgWinClose();
                    MBDlgWinKill();
                    loss = -coins;
                    total += coins;
                    CharFXPlayPlayer(0xFC, others[i]);
                    MBCoinChangeStatusCreate(others[i], loss);
                    MBCoinTakeCreate(others[i], loss);
                    HuPrcSleep(30);
                } else {
                    name1[0] = 0x18;
                    name1[1] = gPlayers[others[i]].character;
                    name1[2] = 0;
                    MBDlgWinInsertCreate(-1, 0x1E8, (s32)name1, 0, 0, 0, 0);
                    MBDlgWinClose();
                    MBDlgWinKill();
                }
            }
            if (total != 0) {
                MBCoinChangeCreate(playerNo, total);
                MBCoinTakeCreate(playerNo, total);
                HuPrcSleep(30);
            }
            if (diceShown != 0) {
                MBDiceNumberDisp(GwSystem.current_player_index);
            }
            MBKSuitMotionSet(0, 2);
        }
    }
    if (mbDiceMoveNum == 0) {
        MBItemKSuitEnd();
    }
}

// If the current player's turn is a suit turn, run the board's suit-off hook and clear the mark.
void MBItemKSuitEnd(void) {
    s32 curPlayerIndex = GwSystem.current_player_index;
    if (gPlayers[curPlayerIndex].turn_status) {
        MBItemSubFunctions[MB_ITEM_HOOK_KSUIT_END]();
        gPlayers[curPlayerIndex].turn_status = 0;
    }
}

// Run the board's Magic Lamp star hook.
void MBItemMajinLampStarExec(void) {
    MBItemSubFunctions[MB_ITEM_HOOK_MAJIN_LAMP_STAR]();
}

// Runs the board's hook for a player who receives the Bowser Bomb.
void MBItemKoopaBombGetExec(void) {
    MBItemSubFunctions[MB_ITEM_HOOK_BOMB_GET]();
}

// TRUE if Bowser gets a turn of his own because a player holds the Bowser Bomb.
s32 MBItemKoopaBombCheck(void) {
    s32 i;

    if (mbBoardData.koopaTalkF != 0) {
        return 1;
    }
    for (i = 0; i < 4; i++) {
        if (gPlayers[i].item == ITEM_BOWSER_BOMB) {
            return 1;
        }
    }
    return 0;
}

// Runs the board's hook at the start of Bowser's turn.
void MBKoopaTurnStartExec(void) {
    MBItemSubFunctions[MB_ITEM_HOOK_KOOPA_START]();
}

// Runs the board's hook when Bowser has stopped on a space.
void MBKoopaTurnEndExec(void) {
    MBItemSubFunctions[MB_ITEM_HOOK_KOOPA_END]();
}

// Runs the board's hook when Bowser moves over a space.
void MBKoopaWalkExec(void) {
    if (GwSystem.current_player_index == 4) {
        MBItemSubFunctions[MB_ITEM_HOOK_KOOPA_WALK]();
    }
}

// Runs the last of the board's item hooks. Nothing calls it.
void MBItemHook13Exec(void) {
    MBItemSubFunctions[MB_ITEM_HOOK_RANDOM_ITEM]();
}
