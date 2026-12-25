/*
 * A test screen for the messages of the game. It shows them group by group in a window that controller 1 can move,
 * turn and scale. Mario Party 3 has the same screen (overlay meschk).
 */
#include "common.h"
#include "gcc/string.h"
#include "types.h"
#include "engine/debug.h"
#include "game/effect.h"
#include "game/save.h"

typedef struct MsgTestEntry {
    /* 0x00 */ u8 *name;
    /* 0x04 */ u32 start;
    /* 0x08 */ u32 end;
} MsgTestEntry; //sizeof 0xC

extern u16 mesChk_ExitF; // the screen ends
extern void mesChk_ExitCheck(omObjData *data);
extern void mesChk_ExitWait(omObjData *data);
extern MsgTestEntry mesChk_EntryTbl[]; // groups of messages
extern s16 mesChk_Models[]; // the models
extern s16 mesChk_ModelNum; // number of models
extern s16 mesChk_WinX; // x of the window
extern s16 mesChk_WinY; // y of the window
extern f32 mesChk_WinRot; // angle of the window
extern f32 mesChk_WinScale; // size of the window
extern s16 mesChk_Win; // the window
extern s16 mesChk_Timer; // time in frames, shown in seconds

void mesChk_Main(void);
void mesChk_AnimTestProc(void);
void mesChk_WinShowProc(void);
void mesChk_MesView(void);

// Entry of the message test.
void mesChk_OvlEntry(void) {
    omObjData *obj;

    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(0x19);
    omInitObjMan(0x33, 10);
    HuWinInit();
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutView);
    Center.y = 100.0f;
    CZoom = 600.0f;
    CRot.x = -30.0f;
    omSetStatBit(obj, OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    if (omdispinfo != 0) {
        omdispinfo = 0;
        pfWinClose(omDbgWinNo);
        omDbgWinNo = -1;
    }
    omAddObj(0x2710, 0, 0, -1, mesChk_ExitCheck);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 100.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightColorSet(3, 0, 0, 0);
    omAddPrcObj(mesChk_Main, 0x3F00, 0x800, 0);
    omAddPrcObj(mesChk_AnimTestProc, 0x3F00, 0x800, 0);
    omAddPrcObj(mesChk_WinShowProc, 0x3F00, 0x800, 0);
    InitFadeIn(0, 0);
    Hu3DBackClearSet(1);
    Hu3DBGColorSet(0xFF, 0xFF, 0xFF);
}

// Shows characters and runs the message viewer.
void mesChk_Main(void) {
    s16 size[2];
    s16 chars[6] = { 2, 3, 7, 4, 5, 6 };
    s16 model;
    s16 i;

    for (i = 0; i < 6; i++) {
        model = ModelRead3((chars[i] << 16) | 0xD1, 0xAA9);
        mesChk_Models[mesChk_ModelNum++] = model;
        HuCharTexAnimLoad(model, 2, i, (chars[i] << 16) | 0xDF);
        ModelRead3(chars[i] << 16, 8);
        Hu3DModelPosSet(model, (i - 3) * 100 + 50, 0.0f, 0.0f);
        Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    }
    mesChk_MesView();
    mesChk_ExitF = 1;
    HuWinAllKill();
    while (TRUE) {
        HuPrcVSleep();
    }

    // NO-EFFECT-REVIEW: this part never runs, and the compiler drops its instructions. The ROM keeps what they left behind:
    // the four strings, the two halfwords of size, and room for a call with 9 or 10 words. HuWinMesMaxSizeGet takes a size
    // like that and any number of messages. No other code creates the window that the functions below move and rotate.
    // The strings and their order are certain. The calls and their other arguments are a guess.
    HuWinMesMaxSizeGet(8, size, 0, 0, 0, 0, 0, 0, 0, 0);
    mesChk_Win = HuWinPortraitCreate(0, 50, 44, size[0], size[1], 0);
    // postal mark, "houkou"
    HuWinMesSet(mesChk_Win, (s32)"\x81\xA7\x82\xD9\x82\xA4\x82\xB1\x82\xA4", -1, -1);
    osSyncPrintf("%d\n", mesChk_Win);
    // the big messages of the minigames: START, FINISH, win, lose, MISS, GREAT, NEW REC, READY GO, DRAW and others
    HuWinMesSet(mesChk_Win, (s32)
        "\x95\xC5\x81\x6D\x81\x83\x83\x58\x83\x5E\x81\x5B\x83\x67\x82\x50\x81\x84\x81\x6E\x81\x40\x81\x83\x83\x74\x83\x42"
        "\x83\x6A\x83\x62\x83\x56\x83\x85\x82\x50\x81\x84"
        "\x8D\x73\x81\x88\x81\x83\x82\xB5\x82\xE5\x82\xA4\x82\xE8\x81\x84\x81\x40\x81\x83\x82\xDC\x82\xAF\x81\x84"
        "\x8D\x73\x81\x83\x83\x4A\x83\x58\x83\x5E\x83\x80\x82\x4F\x81\x84\x81\x40\x81\x83\x83\x74\x83\x8B\x83\x4A\x83\x58"
        "\x83\x5E\x83\x80\x81\x84"
        "\x8D\x73\x81\x83\x83\x7E\x83\x58\x81\x49\x81\x84\x81\x40\x81\x83\x83\x4E\x81\x4A\x83\x8C\x83\x43\x83\x67\x81\x49"
        "\x81\x84\x81\x40\x81\x83\x82\x6D\x82\x64\x82\x76\x81\x40\x82\x71\x82\x64\x82\x62\x81\x49\x81\x84"
        "\x8D\x73\x81\x83\x82\x71\x82\x64\x82\x60\x82\x63\x82\x78\x81\x40\x82\x66\x82\x6E\x81\x49\x81\x84\x81\x40\x81\x83"
        "\x83\x60\x81\x5B\x83\x80\x82\x76\x82\x68\x82\x6D\x81\x84"
        "\x8D\x73\x81\x83\x83\x67\x81\x4A\x83\x8D\x81\x5B\x81\x84\x81\x40\x81\x83\x83\x5E\x83\x43\x83\x80\x83\x41\x83\x62"
        "\x83\x74\x81\x4B\x81\x84\x81\x40\x81\x83\x83\x58\x83\x67\x83\x89\x83\x43\x83\x4E\x81\x84"
        "\x8D\x73\x81\x83\x82\x60\x82\x6B\x82\x6B\x82\x76\x82\x68\x82\x6D\x81\x84\x81\x40\x81\x83\x82\x52\x82\x76\x82\x68"
        "\x82\x6D\x81\x84\x81\x40\x81\x83\x82\x62\x82\x6B\x82\x71\x81\x84"
        "\x8D\x73\x93\xC1\x93\xF1\x82\xA0\x82\xA0\x82\xA0\x81\x83\x93\xC1\x93\xF1\x81\x84",
        -1, -1);
    // "CONGRATULATIONS" in full width letters (Shift-JIS)
    HuWinMesSet(mesChk_Win, (s32)"\x82\x62\x82\x6E\x82\x6D\x82\x66\x82\x71\x82\x60\x82\x73\x82\x74\x82\x6B\x82\x60\x82\x73\x82\x68\x82\x6E\x82\x6D\x82\x72", -1, -1);
}

// Moves, turns and scales the window with controller 1.
void mesChk_WinControl(void) {
    s16 stickX;
    s16 stickY;

    if (mesChk_Win >= 0) {
        stickX = HuPadStkX[0];
        stickY = -HuPadStkY[0];
        mesChk_WinX += stickX / 10.0f;
        mesChk_WinY += stickY / 10.0f;
        HuWinPosSet(mesChk_Win, mesChk_WinX, mesChk_WinY);
        if (HuPadBtn[0] & L_TRIG) {
            mesChk_WinRot += 5.0;
        }
        if (HuPadBtn[0] & R_TRIG) {
            mesChk_WinRot -= 5.0;
        }
        HuWinZRotSet(mesChk_Win, mesChk_WinRot);
        if (HuPadBtn[0] & Z_TRIG) {
            mesChk_WinScale += 0.1f;
        }
        HuWinScaleSet(mesChk_Win, mesChk_WinScale, mesChk_WinScale);
        GMesTimerValueSet(mesChk_Timer-- / 30);
    }
}

// Shows the messages group by group.
void mesChk_MesView(void) {
    s16 pos[2];
    s16 win2;
    s16 win;
    s16 count;
    s16 done;
    MsgTestEntry *e;
    u8 *mes;
    u8 *p;
    s16 i;
    s16 idx;
    s16 msg;
    s32 big;
    s16 noWait;

    for (count = 0; mesChk_EntryTbl[count].start != 0xFFFF; count++) {
    }
    win = HuWinPortraitCreate(-1, 60, 20, 200, 20, 0);
    HuWinPortraitOpen(win);
    done = 0;
    idx = 0;
    do {
        e = &mesChk_EntryTbl[idx];
        for (i = 0; i < strlen((char *)e->name); i++) {
            if (e->name[i] == '.') {
                e->name[i] = 0x85;
            }
            if (e->name[i] == '!') {
                e->name[i] = 0xC2;
            }
            if (e->name[i] == '_' || e->name[i] == '-') {
                e->name[i] = '=';
            }
        }
        HuWinMesClear(win);
        HuWinMesSet(win, (s32)e->name, -1, -1);
        HuWinMesRangeSizeGet(pos, e->start, e->end);
        mes = HuStrRead(e->start);
        for (i = 0, p = mes; i < 5; i++, p++) {
            if (p[0] == 0x1A && p[1] == 0x1A && p[2] == 0x1A) {
                break;
            }
        }
        HuStrFree(mes);
        if (i == 5) {
            win2 = HuWinPortraitCreate(0, 50, 44, pos[0], pos[1], 0);
            big = 0;
        } else {
            win2 = HuWinPortraitCreate(7, 50, 44, pos[0], pos[1], 0);
            big = 1;
        }
        HuWinAdvanceButtonSet(win2, 0x3F);
        HuWinPortraitOpen(win2);
        msg = e->start;
        while ((u32)msg <= e->end) {
            HuWinMesClear(win2);
            mes = HuStrRead(msg);
            p = mes;
            noWait = 0;
            while (*p != 0) {
                if (*p == 0xFF) {
                    noWait = 1;
                    break;
                }
                p += *p == 0x18;
                p++;
            }
            p = mes;
            for (i = 0; i < 5; i++, p++) {
                if (p[0] == 0x1A && p[1] == 0x1A && p[2] == 0x1A) {
                    break;
                }
            }
            if (big == 1 && i == 5) {
                HuWinPortraitChange(win2, 0);
                big = 0;
            } else if (i != 5 && big != 1) {
                HuWinPortraitChange(win2, 7);
                big = 1;
            }
            HuStrFree(mes);
            HuWinMesSet(win2, msg, -1, -1);
            while (HuWinStatGet(win2) != 0) {
                HuPrcVSleep();
            }
            if (HuWinData[win2].choiceNum != 0) {
                HuWinChoiceWait(win2, 0, 0);
            } else if (noWait == 0) {
                while (!(HuPadBtnDown[0] & (A_BUTTON | B_BUTTON | L_TRIG | R_TRIG | U_CBUTTONS | D_CBUTTONS | L_CBUTTONS | R_CBUTTONS))) {
                    HuPrcVSleep();
                }
            }
            if ((HuWinData[win2].btn & 0x4000) || (HuPadBtnDown[0] & B_BUTTON)) {
                if (e->start < msg) {
                    msg -= 2;
                } else {
                    msg -= 1;
                }
            }
            if ((HuWinData[win2].btn & 8) || (HuPadBtnDown[0] & U_CBUTTONS)) {
                if (idx != 0) {
                    idx -= 2;
                } else {
                    idx -= 1;
                }
                break;
            }
            if ((HuWinData[win2].btn & 4) || (HuPadBtnDown[0] & D_CBUTTONS)) {
                break;
            }
            if ((HuWinData[win2].btn & 2) || (HuPadBtnDown[0] & L_CBUTTONS)) {
                if (idx - 5 >= 0) {
                    idx -= 6;
                } else {
                    idx = -1;
                }
                break;
            }
            if ((HuWinData[win2].btn & 1) || (HuPadBtnDown[0] & R_CBUTTONS)) {
                if (idx + 5 < count) {
                    idx += 4;
                } else {
                    idx = count - 1;
                }
                break;
            }
            if ((HuPadBtn[0] & (L_TRIG | R_TRIG)) == (L_TRIG | R_TRIG)) {
                done = 1;
                break;
            }
            msg++;
        }
        HuWinKill(win2);
        HuWinData[win2].btn = 0;
        idx++;
        if (idx >= count) {
            idx--;
        }
    } while (done == 0);
}

// Fades out at the end.
void mesChk_ExitCheck(omObjData *obj) {
    if ((mesChk_ExitF != 0) || (omSysExitReq != 0)) {
        InitFadeOut(0, 8);
        obj->func = mesChk_ExitWait;
        HuAudSeqFadeOut(0x3C);
    }
}

// Returns after the fade.
void mesChk_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}

// L shows or hides the window.
void mesChk_WinShowProc(void) {
    s16 shown;

    do {
        HuPrcVSleep();
    } while (mesChk_Win == -1);
    shown = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (HuPadBtnDown[0] & L_TRIG) {
            shown ^= 1;
            if (shown) {
                HuWinDispOff(mesChk_Win);
                HuWinAttrChange(mesChk_Win, WIN_ATTR_STOP, WIN_ATTR_STOP);
            } else {
                HuWinAttrChange(mesChk_Win, WIN_ATTR_STOP, 0);
                HuWinDispOn(mesChk_Win);
            }
        }
    }
}

// Plays a motion on a character.
void mesChk_AnimTestProc(void) {
    HmfBakedMotion *anim;
    s16 model;
    s16 motion;
    s16 frame;

    model = ModelRead3(0x700D1, 0x2A9);
    motion = ModelRead3(0x70001, 8);
    Hu3DMotionCopy(model, motion);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 100.0f);
    anim = Hu3DMotionBake(model, 2);
    frame = 0;
    while (TRUE) {
        HuPrcVSleep();
        if (mesChk_ExitF) {
            break;
        }
        Hu3DMotionBakeSet(model, anim, frame);
        if (frame >= Hu3DModelMotionMaxTimeGet(motion)) {
            frame = 0;
        }
        frame += 2;
    }
    Hu3DMotionBakeKill(anim);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Text that the tables of this overlay point to
const char mesChk_Name_Empty[] = "";
const char mesChk_Name_yakushoku[] = "yakushoku.htm";
const char mesChk_Name_ufo[] = "ufo.htm";
const char mesChk_Name_TrialOP[] = "TrialOP.htm";
const char mesChk_Name_TrialED[] = "TrialED.htm";
const char mesChk_Name_trial[] = "trial.htm";
const char mesChk_Name_teresa[] = "teresa.htm";
const char mesChk_Name_star_ichi[] = "star_ichi.htm";
const char mesChk_Name_stageselect[] = "stageselect.htm";
const char mesChk_Name_studium[] = "studium.htm";
const char mesChk_Name_soundmemo[] = "soundmemo.htm";
const char mesChk_Name_syuppo[] = "syuppo.htm";
const char mesChk_Name_save[] = "save.htm";
const char mesChk_Name_sample[] = "sample.htm";
const char mesChk_Name_ruledemo[] = "ruledemo.htm";
const char mesChk_Name_result_detil[] = "result_detil.htm";
const char mesChk_Name_result[] = "result.htm";
const char mesChk_Name_questOP[] = "questOP.htm";
const char mesChk_Name_questMap[] = "questMap.htm";
const char mesChk_Name_questED[] = "questED.htm";
const char mesChk_Name_questdok[] = "questdok.htm";
const char mesChk_Name_quest9[] = "quest9.htm";
const char mesChk_Name_quest8[] = "quest8.htm";
const char mesChk_Name_quest7[] = "quest7.htm";
const char mesChk_Name_quest6[] = "quest6.htm";
const char mesChk_Name_quest5[] = "quest5.htm";
const char mesChk_Name_quest4[] = "quest4.htm";
const char mesChk_Name_quest3[] = "quest3.htm";
const char mesChk_Name_quest2[] = "quest2.htm";
const char mesChk_Name_quest1[] = "quest1.htm";
const char mesChk_Name_practice[] = "practice.htm";
const char mesChk_Name_playdata[] = "playdata.htm";
const char mesChk_Name_play[] = "play.htm";
const char mesChk_Name_pause[] = "pause.htm";
const char mesChk_Name_parade[] = "parade.htm";
const char mesChk_Name_optionhouse[] = "optionhouse.htm";
const char mesChk_Name_opening[] = "opening.htm";
const char mesChk_Name_Opdemo[] = "Opdemo.htm";
const char mesChk_Name_omakegame[] = "omakegame.htm";
const char mesChk_Name_name[] = "name.htm";
const char mesChk_Name_mystery_mansion[] = "mystery-mansion.htm";
const char mesChk_Name_musicmemo[] = "musicmemo.htm";
const char mesChk_Name_minikoopa[] = "minikoopa.htm";
const char mesChk_Name_mucho[] = "mucho.htm";
const char mesChk_Name_mgshop[] = "mgshop.htm";
const char mesChk_Name_mgrecord[] = "mgrecord.htm";
const char mesChk_Name_mglandoverview[] = "mglandoverview.htm";
const char mesChk_Name_mghiroba[] = "mghiroba.htm";
const char mesChk_Name_mgchara[] = "mgchara.htm";
const char mesChk_Name_mg_title[] = "mg-title.htm";
const char mesChk_Name_map6koopa[] = "map6koopa.htm";
const char mesChk_Name_map6ika[] = "map6ika.htm";
const char mesChk_Name_map6end[] = "map6end.htm";
const char mesChk_Name_map5koopa[] = "map5koopa.htm";
const char mesChk_Name_map5end[] = "map5end.htm";
const char mesChk_Name_map4koopa[] = "map4koopa.htm";
const char mesChk_Name_map4end[] = "map4end.htm";
const char mesChk_Name_map3teresa[] = "map3teresa.htm";
const char mesChk_Name_map3koopa[] = "map3koopa.htm";
const char mesChk_Name_map3event[] = "map3event.htm";
const char mesChk_Name_map3end[] = "map3end.htm";
const char mesChk_Name_map2koopa[] = "map2koopa.htm";
const char mesChk_Name_map2end[] = "map2end.htm";
const char mesChk_Name_map1koopa[] = "map1koopa.htm";
const char mesChk_Name_map1end[] = "map1end.htm";
const char mesChk_Name_last5turn_koopa[] = "last5turn_koopa.htm";
const char mesChk_Name_last5turn[] = "last5turn.htm";
const char mesChk_Name_koopa_pause[] = "koopa_pause.htm";
const char mesChk_Name_koopa_op[] = "koopa_op.htm";
const char mesChk_Name_koopa_masu[] = "koopa_masu.htm";
const char mesChk_Name_koopa_laser[] = "koopa_laser.htm";
const char mesChk_Name_koopa_item[] = "koopa_item.htm";
const char mesChk_Name_koopa_bank[] = "koopa_bank.htm";
const char mesChk_Name_kinopio[] = "kinopio.htm";
const char mesChk_Name_kettou[] = "kettou.htm";
const char mesChk_Name_kakushiblock[] = "kakushiblock.htm";
const char mesChk_Name_jimukyoku[] = "jimukyoku.htm";
const char mesChk_Name_itemspec[] = "itemspec.htm";
const char mesChk_Name_itemshop[] = "itemshop.htm";
const char mesChk_Name_item[] = "item.htm";
const char mesChk_Name_inst_omake[] = "inst-omake.htm";
const char mesChk_Name_inst_item[] = "inst-item.htm";
const char mesChk_Name_inst_chara[] = "inst-chara.htm";
const char mesChk_Name_inst_bonus[] = "inst-bonus.htm";
const char mesChk_Name_inst_battle[] = "inst-battle.htm";
const char mesChk_Name_inst_4[] = "inst-4.htm";
const char mesChk_Name_inst_2vs2[] = "inst-2vs2.htm";
const char mesChk_Name_inst_1vs3[] = "inst-1vs3.htm";
const char mesChk_Name_hojiro[] = "hojiro.htm";
const char mesChk_Name_heiho[] = "heiho.htm";
const char mesChk_Name_hanachan[] = "hanachan.htm";
const char mesChk_Name_ghost_party[] = "ghost-party.htm";
const char mesChk_Name_eye_kun[] = "eye_kun";
const char mesChk_Name_entrance[] = "entrance.htm";
const char mesChk_Name_Eddemo[] = "Eddemo.htm";
const char mesChk_Name_DuelMode[] = "DuelMode.htm";
const char mesChk_Name_dossun[] = "dossun.htm";
const char mesChk_Name_dokan[] = "dokan.htm";
const char mesChk_Name_charname[] = "charname.htm";
const char mesChk_Name_bigteresa[] = "bigteresa.htm";
const char mesChk_Name_BattleMode[] = "BattleMode.htm";
const char mesChk_Name_battle_masu[] = "battle-masu.htm";
const char mesChk_Name_battan[] = "battan.htm";
const char mesChk_Name_bank_masu[] = "bank-masu.htm";
const char mesChk_Name_akazu_key[] = "akazu_key.htm";
const char mesChk_Name_ex_masu[] = "!-masu.htm";
const char mesChk_Name_ex_koopa[] = "!-koopa.htm";
