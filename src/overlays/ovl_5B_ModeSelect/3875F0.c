/*
 * The Option Laboratory of the main menu: records, songs, sounds, stereo or mono, erasing the saved data and,
 * once it is open, the Credits Machine. modesel_OptionMain runs the room, every machine has a function of its own.
 * In Mario Party 3 this is an overlay of its own (option).
 */
#include "common.h"
#include "types.h"
#include "game/mgmode.h"
#include "game/gamework_data.h"
#include "game/hmfman.h"
#include "game/board.h"
#include "game/effect.h"
#include "game/matrix.h"
#include "game/save.h"
#include "game/mgno.h"
#include "libfuncs.h"
#include "game/ovlno.h"
#include "game/sysflag.h"

#define SHOW_TIME(minute, second)                                      \
    sprintf(text[i * 3], "\x05%d\x05", value = record / (minute));     \
    HuWinInsertMesSet(window, (u32)text[i * 3], 0);                  \
    rest = record - value * (minute);                                  \
    sprintf(text[i * 3 + 1], "\x05%02d\x05", value = rest / (second)); \
    HuWinInsertMesSet(window, (u32)text[i * 3 + 1], 1);              \
    rest -= value * (second);                                          \
    value = rest * (1.0f / (second)) * 100.0f;                         \
    sprintf(text[i * 3 + 2], "\x05%02d\x05", value);                   \
    HuWinInsertMesSet(window, (u32)text[i * 3 + 2], 2)

typedef struct FrameWork {
    /* 0x00 */ s16 frame;
    /* 0x02 */ s16 count;
    /* 0x04 */ Vec start;
    /* 0x10 */ Vec end;
    /* 0x1C */ char unk_1C[0x10];
} FrameWork;

typedef struct MusicTrack {
    /* 0x00 */ s16 musicId;
    /* 0x02 */ u8 bank;
} MusicTrack;

typedef struct MusicPage {
    /* 0x00 */ s32 mess;
    /* 0x04 */ MusicTrack *tracks;
    /* 0x08 */ u8 count;
} MusicPage;

extern s16 modesel_SheetAnim; // picture of the data sheet
extern s16 modesel_SheetSpr; // the data sheet behind the records
extern s16 modesel_PlayerTexNo; // label of the record
extern s16 modesel_PlayerTexAnim; // other picture for the label
extern s16 modesel_GameUnlockCount; // minigames that are unlocked
extern s16 modesel_OptionWin; // window of the option room
extern s16 modesel_OptionChangeF; // another machine was just chosen
extern s16 modesel_ChoiceNo; // part of the menu: 1 map, 3 and 6 Option Laboratory
extern s16 modesel_CreditsF; // flag 0xB: the Credits Machine is finished
extern s16 modesel_Models[]; // models of the screen
extern s16 modesel_Motions[]; // their motions
extern s16 modesel_MonoF; // is the sound mono
extern s16 modesel_ControlPort; // controller that chooses
extern s16 modesel_BowserLandF; // flag 1: the sixth board is open
extern s16 modesel_ExitMode; // how the screen is left
extern s16 modesel_CreditsFirstF; // the Credits Machine still has to be shown
extern s16 modesel_SelectNo; // entry that was chosen
extern s16 modesel_NextOvl; // overlay that comes next
extern s16 modesel_CursorDispF; // is the cursor shown
extern s16 modesel_ExitF; // the screen ends
extern s16 modesel_ExitReadyF; // can the screen be left
extern s16 modesel_EntryMode; // how the screen was entered
extern s16 modesel_ProfessorAskF; // the question about the records is open
extern s16 modesel_AssistantAskF; // the question about erasing is open
extern CursorPlace modesel_OptionCursorPos[]; // places of the cursor in the option room
extern s16 modesel_OptionMesTbl[]; // messages of the choices
extern s16 modesel_OptionViewTbl[]; // camera of each choice
extern s16 modesel_OptionFirstF; // the way back from the credits is done
extern s16 modesel_SettingChangeF; // the settings have to be saved
extern s32 modesel_ProfessorIdleF; // does the professor move by himself
extern s16 modesel_RecordBoardOrder[]; // boards in the order of the records
extern s32 modesel_RecordBoardFile[]; // pictures of the boards
extern s32 modesel_RecordFaceFile[]; // faces of the characters
extern s32 modesel_RecordTimeTbl[]; // minigame of each line
extern s16 modesel_AssistantIdleF; // does the assistant move by himself
extern s16 modesel_ListBackF; // the list goes back to its place
extern s16 modesel_ListModel; // model of the open list
extern s16 modesel_ListShadow; // its shadow
extern Vec modesel_ListPos; // place of this model
extern Vec modesel_AssistantPos; // place of the assistant
extern s16 modesel_TypeToBuyList[][72]; // unlocked minigames of each type, not bought
extern s16 modesel_TypeToBuyCount[]; // how many these are
extern s16 modesel_TypeTotal[]; // all minigames of each type
extern s16 modesel_TypeBoughtCount[]; // bought minigames of each type
extern s16 modesel_GameToBuyCount; // unlocked, but not bought
extern s16 modesel_GameBoughtCount; // bought minigames
extern s16 modesel_GameTotal; // all minigames
extern s16 modesel_TypeBoughtList[][72]; // these minigames
extern s16 modesel_MusicPageNo; // page of the list of songs
extern s16 modesel_SoundPageNo; // page of the list of sounds
extern Vec modesel_ListRot; // direction of this model
extern MusicPage modesel_MusicPageTbl[]; // pages of the list of songs
extern MusicPage modesel_MusicPageExtraA; // page that is opened later
extern MusicPage modesel_MusicPageExtraB; // page that is opened later
extern MusicPage modesel_MusicPageExtraC; // page that is opened later
extern MusicPage modesel_MusicPages[]; // pages that are open
extern MusicTrack modesel_MusicTracks[]; // songs of all open pages
extern MusicTrack modesel_SoundTbl[]; // sounds of the list
extern s16 modesel_SoundPageTbl[]; // message and number of sounds of each page

void modesel_ProfessorProc(void);
void modesel_AssistantProc(void);
void modesel_CameraMoveExec(s16 index, s16 count, s16 mode, void (*callback)(FrameWork *work));
void modesel_HookScreenPosGet(s16, Vec2f *, f32 (*)[4]);
void modesel_ScreenToWorld(s16 index, f32 dist, Vec2f *screen, Vec *out);
s16 modesel_PageWinCreate(s16 x, s16 y);
s16 modesel_BackWinCreate(s16 x, s16 y);
s32 modesel_RecordPlayCount(void);
s32 modesel_RecordCharacter(void);
s32 modesel_RecordTime(void);
s32 modesel_RecordDriversEd(void);
s16 modesel_MesExec(s16 window, u32 mess, s16 choice);
void modesel_MusicListExec(void);
void modesel_SoundListExec(void);
void modesel_StereoSwitch(void);
void modesel_CreditsExec(void);
void modesel_RecordExec(void);
void modesel_EraseExec(void);
void modesel_CursorPlaceSet(s16);
void modesel_CursorSpeedSet(s16);
void modesel_CursorJump(s16);
void modesel_CursorTableSet(s32 *);
void modesel_CameraSet(s16 index);
void modesel_HookPosGet(s16 mdl, Vec *out, f32 (*hook)[4]);
void modesel_PlayerRecordOff(void);
void modesel_PlayerRecordOn(s16 type);
void modesel_ListMoveCallback(FrameWork *work);
void modesel_EraseEnd(s32 jump);
void modesel_GamesCount(void);

// Loads what the options need.
void modesel_OptionInit(void) {
    void *data;

    omAddPrcObj(modesel_ProfessorProc, 0x3F00, 0x800, 0);
    omAddPrcObj(modesel_AssistantProc, 0x3F00, 0x800, 0);
    Hu3DMotionSpeedSet(modesel_Models[7], 0.5f);
    modesel_SheetAnim = espFileLoad(0x900FD);
    modesel_SheetSpr = InitEspriteSlot(modesel_SheetAnim, 0, 1);
    espPosSet(modesel_SheetSpr, 160, 120);
    espDispOff(modesel_SheetSpr);
    espTPLvlSet(modesel_SheetSpr, 256);
    HuMtxTransF(HmfModelData[modesel_Models[20]].mtx, 30.0f, -8.0f, 0.0f);
    Hu3DMtxScaleApply(HmfModelData[modesel_Models[20]].mtx, 1.1f, 1.1f, 1.1f);
    Hu3DMtxCopy(HmfModelData[modesel_Models[17]].mtx, HmfModelData[modesel_Models[20]].mtx);
    HmfModelObjAttrSet(modesel_Models[20], 0x80000000, 0x80000000);
    Hu3DModelRemakeStatic(modesel_Models[20]);
    Hu3DModelDynamicFree(modesel_Models[20]);
    HmfModelObjAttrSet(modesel_Models[17], 0x80000000, 0x80000000);
    Hu3DModelRemakeStatic(modesel_Models[17]);
    Hu3DModelDynamicFree(modesel_Models[17]);
    data = DataRead(0x90064);
    HmfAnimCreate(HmfModelData[modesel_Models[23]].hmf, data, 0, "c167n_0_DEF");
    DataClose(data);
    Hu3DModelRemakeStatic(modesel_Models[23]);
    Hu3DModelDynamicFree(modesel_Models[23]);
    data = DataRead(0x9006D);
    HmfAnimCreate(HmfModelData[modesel_Models[32]].hmf, data, 0, "c168n_0_DEF");
    DataClose(data);
    Hu3DModelRemakeStatic(modesel_Models[32]);
    Hu3DModelDynamicFree(modesel_Models[32]);
    if (modesel_MonoF == 0) {
        Hu3DMotionSet(modesel_Models[12], modesel_Motions[12]);
    } else {
        Hu3DMotionSet(modesel_Models[12], modesel_Motions[13]);
    }
    Hu3DMotionAttrChange(modesel_Models[12], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    data = DataRead(0x90051);
    modesel_PlayerTexNo = HmfAnimCreate(HmfModelData[modesel_Models[12]].hmf, data, 0, "rc_ban_DEF");
    DataClose(data);
    Hu3DModelRemakeStatic(modesel_Models[12]);
    Hu3DModelDynamicFree(modesel_Models[12]);
    data = DataRead(0x90050);
    modesel_PlayerTexAnim = HuAnimDataRead(data);
    DataClose(data);
    HmfAnimHide(HmfModelData[modesel_Models[12]].hmf);
    modesel_OptionChangeF = 0;
}

// The Option Laboratory: chooses a machine and runs it.
void modesel_OptionMain(void) {
    s16 size[2];
    s16 window;
    s16 step;
    s16 answer;
    s16 changed;

    modesel_SettingChangeF = 0;
    changed = 0;
    modesel_CursorTableSet((s32 *)modesel_OptionCursorPos);
    modesel_CursorSpeedSet(15);
    HuWinMesRangeSizeGet(size, 0x4EA, 0x502);
    window = modesel_OptionWin = HuWinPortraitCreate(-1, (320 - size[0]) / 2, 180, size[0], size[1], 0);
    HuWinPadMaskSet(window, 1 << modesel_ControlPort);
    HuWinAttrChange(window, WIN_ATTR_ALT_SOUND, WIN_ATTR_ALT_SOUND);
    HuWinData[window].sfxId = 0x9E;
    HuWinMesSpeedSet(window, 0);
    modesel_CursorJump(0);
    if (modesel_CreditsFirstF != 0) {
        HuWinPortraitOpen(window);
        modesel_CreditsFirstF = 0;
        HuWinMesSet(window, 0x4EB, -1, -1);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
        HuWinDispOff(window);
        modesel_CameraMoveExec(13, 20, 1, (void *)-1);
        HuPrcSleep(40);
        modesel_CameraMoveExec(7, 20, 1, (void *)-1);
        HuWinDispOn(window);
        HuWinMesSet(window, 0x4EC, -1, -1);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
        _SetFlag(FLAG_OPTION_EXTRA_SEEN);
        modesel_SelectNo = -1;
        modesel_SettingChangeF = 1;
    } else if (modesel_EntryMode == 2 && modesel_OptionFirstF == 0) {
        modesel_SelectNo = 5;
        changed = 1;
        modesel_OptionFirstF = 1;
    } else {
        HuWinPortraitOpen(window);
        HuWinMesSet(window, 0x4EA, -1, -1);
        while (HuWinStatGet(window) != 0) {
            HuPrcVSleep();
        }
        modesel_SelectNo = -1;
    }
    while (TRUE) {
        HuPrcVSleep();
        modesel_OptionChangeF = 0;
        step = 0;
        if (HuPadStkX[modesel_ControlPort] > 30) {
            step = -1;
        }
        if (HuPadStkX[modesel_ControlPort] < -30) {
            step = 1;
        }
        if ((HuPadBtnDown[modesel_ControlPort] & B_BUTTON) && modesel_SelectNo != 4) {
            modesel_SelectNo = 4;
            modesel_CursorDispF = 1;
            modesel_CursorPlaceSet(4);
            HuWinDispOff(window);
            HuAudFXPlay(1);
            modesel_CameraMoveExec(modesel_OptionViewTbl[modesel_SelectNo], 20, 1, (void *)-1);
            modesel_OptionChangeF = 1;
            changed = 1;
        }
        if (step != 0 || (modesel_SelectNo == -1 && (HuPadBtnDown[modesel_ControlPort] & A_BUTTON))) {
            HuWinDispOff(window);
            HuAudFXPlay(1);
            if (modesel_SelectNo != -1) {
                if (modesel_CreditsF == 0 && modesel_SelectNo + step == 5) {
                    step *= 2;
                }
                modesel_SelectNo += step;
                if (modesel_SelectNo > 6) {
                    modesel_SelectNo = 0;
                }
                if (modesel_SelectNo < 0) {
                    modesel_SelectNo = 6;
                }
                modesel_CursorDispF = 1;
                modesel_CursorPlaceSet(modesel_SelectNo);
                Hu3DModelAttrChange(modesel_Models[6], HU3D_ATTR_DISPOFF, 0);
                modesel_CameraMoveExec(modesel_OptionViewTbl[modesel_SelectNo], 15, 1, (void *)-1);
                Hu3DModelAttrChange(modesel_Models[6], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            } else {
                step = (step < 0) ? 6 : 0;
                modesel_SelectNo = step;
                modesel_CameraMoveExec(modesel_OptionViewTbl[modesel_SelectNo], 15, 1, (void *)-1);
                modesel_CursorJump(modesel_SelectNo);
                modesel_CursorDispF = 1;
            }
            modesel_OptionChangeF = 1;
            changed = 1;
            HuPrcVSleep();
            modesel_OptionChangeF = 0;
        }
        if (changed == 0 && (HuPadBtnDown[modesel_ControlPort] & A_BUTTON)) {
            HuAudFXPlay(2);
            switch (modesel_SelectNo) {
                case 0:
                    modesel_ProfessorAskF = 1;
                    answer = modesel_MesExec(window, 0x4EE, 0);
                    modesel_ProfessorAskF = 0;
                    if (answer == -1 || answer == 1) {
                        break;
                    }
                    HuWinMesClear(window);
                    HuWinDispOff(window);
                    modesel_CursorDispF = 0;
                    modesel_RecordExec();
                    break;
                case 1:
                    answer = modesel_MesExec(window, 0x4F5, 0);
                    if (answer == -1 || answer == 1) {
                        break;
                    }
                    HuWinDispOff(window);
                    modesel_CursorDispF = 0;
                    modesel_MusicListExec();
                    break;
                case 2:
                    answer = modesel_MesExec(window, 0x4F3, 0);
                    if (answer == -1 || answer == 1) {
                        break;
                    }
                    HuWinMesClear(window);
                    HuWinDispOff(window);
                    modesel_CursorDispF = 0;
                    modesel_SoundListExec();
                    break;
                case 3:
                    if (modesel_MonoF == 0) {
                        answer = modesel_MesExec(window, 0x4F0, 0);
                    } else {
                        answer = modesel_MesExec(window, 0x4F1, 0);
                    }
                    if (answer == -1 || answer == 1) {
                        break;
                    }
                    HuWinDispOff(window);
                    modesel_CursorDispF = 0;
                    modesel_SettingChangeF = 1;
                    modesel_StereoSwitch();
                    break;
                case 4:
                    answer = modesel_MesExec(window, 0x502, 0);
                    if (answer == -1 || answer == 1) {
                        break;
                    }
                    modesel_CursorDispF = 0;
                    HuWinPortraitClose(window, 0);
                    HuWinKill(window);
                    Hu3DModelAttrChange(modesel_Models[6], HU3D_ATTR_DISPOFF, 0);
                    HuAudSeqFadeOut(20);
                    HuPrcSleep(3);
                    if (modesel_SettingChangeF != 0) {
                        SLSaveSettings();
                    }
                    modesel_CameraMoveExec(14, 20, 0, (void *)-1);
                    return;
                case 5:
                    answer = modesel_MesExec(window, 0x500, 0);
                    if (answer == -1 || answer == 1) {
                        break;
                    }
                    modesel_CursorDispF = 0;
                    HuWinDispOff(window);
                    modesel_CreditsExec();
                    break;
                case 6:
                    modesel_AssistantAskF = 1;
                    answer = modesel_MesExec(window, 0x4F7, 0);
                    if (answer == -1 || answer == 0) {
                        modesel_AssistantAskF = 0;
                        break;
                    }
                    modesel_CursorDispF = 0;
                    HuWinDispOff(window);
                    modesel_EraseExec();
                    modesel_AssistantAskF = 0;
                    break;
            }
            changed = 1;
            modesel_CursorDispF = 1;
            HuPrcSleep(5);
        }
        if (changed != 0) {
            HuWinMesClear(window);
            if (HuWinAttrGet(window) & 8) {
                HuWinPortraitOpen(window);
            }
            HuWinMesSet(window, modesel_OptionMesTbl[modesel_SelectNo], -1, -1);
            while (HuWinStatGet(window) != 0) {
                HuPrcVSleep();
            }
            changed = 0;
        }
    }
}

// Shows a message with a choice and returns the answer.
s16 modesel_MesExec(s16 window, u32 mess, s16 choice) {
    HuWinMesClear(window);
    HuWinMesSet(window, mess, -1, -1);
    while (HuWinStatGet(window) != 0) {
        HuPrcVSleep();
    }
    return HuWinChoiceWait(window, choice, 0);
}

// The Orange Play List: the songs.
void modesel_MusicListExec(void) {
    s16 model = modesel_Models[18];
    s16 shadow = modesel_Models[20];
    s16 listWindow;
    s16 guideWindow;
    s16 page;
    s16 pageCount;
    s16 prevTrack;
    s16 window;
    s16 trackCount;
    s16 choice;
    s16 step;
    s16 bank;
    s16 current;
    s16 i;
    MusicTrack *track;
    f32 scale;
    f32 width;

    modesel_GamesCount();
    trackCount = 0;
    for (i = 0; i < 6; i++) {
        modesel_MusicPages[i] = modesel_MusicPageTbl[i];
        for (track = modesel_MusicPageTbl[i].tracks; track->musicId >= 0; track++, trackCount++) {
            modesel_MusicTracks[trackCount] = *track;
            modesel_MusicPages[i].count++;
        }
    }
    page = 6;
    if (modesel_GameBoughtCount >= 20) {
        modesel_MusicPages[page] = modesel_MusicPageExtraA;
        for (track = modesel_MusicPageExtraA.tracks; track->musicId >= 0; track++, trackCount++) {
            modesel_MusicTracks[trackCount] = *track;
            modesel_MusicPages[page].count++;
        }
        page++;
        if (_CheckFlag(FLAG_COASTER_EASY_CLEAR) != 0 && _CheckFlag(FLAG_COASTER_NORMAL_CLEAR) != 0 && _CheckFlag(FLAG_COASTER_HARD_CLEAR) != 0) {
            modesel_MusicPages[page] = modesel_MusicPageExtraB;
            for (track = modesel_MusicPageExtraB.tracks; track->musicId >= 0; track++, trackCount++) {
                modesel_MusicTracks[trackCount] = *track;
                modesel_MusicPages[page].count++;
            }
            page++;
        }
    }
    if (_CheckFlag(FLAG_CREDITS_SEEN) != 0) {
        modesel_MusicPages[page] = modesel_MusicPageExtraC;
        for (track = modesel_MusicPageExtraC.tracks; track->musicId >= 0; track++, trackCount++) {
            modesel_MusicTracks[trackCount] = *track;
            modesel_MusicPages[page].count++;
        }
        page++;
    }
    modesel_MusicPages[page].tracks = (MusicTrack *)-1;
    modesel_MusicPages[page].mess = -1;
    for (i = 1; i < 3; i++) {
        HmfModelData[model].pos.y += 5.0f;
        HuPrcVSleep();
    }
    width = scale = 1.0f;
    Hu3DMotionSet(model, modesel_Motions[18]);
    while (Hu3DMotionTimeGet(model) < 30.0f) {
        scale -= 0.03f;
        Hu3DModelScaleSet(shadow, width, 1.0f, scale);
        HuPrcVSleep();
    }
    modesel_ListBackF = 0;
    modesel_ListModel = model;
    modesel_ListRot.x = HmfModelData[model].rot.x;
    modesel_ListRot.y = HmfModelData[model].rot.y;
    modesel_ListRot.z = HmfModelData[model].rot.z;
    modesel_ListPos.x = HmfModelData[model].pos.x;
    modesel_ListPos.y = HmfModelData[model].pos.y;
    modesel_ListPos.z = HmfModelData[model].pos.z;
    modesel_ListShadow = shadow;
    HuAudFXPlay(0xA4);
    HuAudFXPlay(0xA8);
    modesel_CameraMoveExec(15, 20, 0, modesel_ListMoveCallback);
    listWindow = window = HuWinCreate(160, 32, 128, 170, 0, 0);
    HuWinPadMaskSet(window, 1 << modesel_ControlPort);
    HuWinAttrChange(window, WIN_ATTR_ALT_SOUND | WIN_ATTR_CURSOR_STILL, WIN_ATTR_ALT_SOUND | WIN_ATTR_CURSOR_STILL);
    HuWinData[window].sfxId = -1;
    HuWinBGTPLvlSet(window, 0);
    HuWinMesSpeedSet(window, 0);
    HuWinMesColSet(window, 1);
    HuWinMesPalFirstSet(window, 0xA0, 0xA0, 0x90);
    guideWindow = window = HuWinCreate(160, 172, 128, 36, 0, 0);
    HuWinBGTPLvlSet(window, 0);
    HuWinMesSpeedSet(window, 0);
    HuWinMesColSet(window, 1);
    HuWinMesPalFirstSet(window, 0xA0, 0xA0, 0x90);
    pageCount = page;
    choice = 0;
    step = 0;
    bank = HuAudBankNext;
    omReverbTypeNext = 1;
    current = -1;
    prevTrack = -2;
    while (TRUE) {
        HuWinMesSet(listWindow, modesel_MusicPages[modesel_MusicPageNo].mess, -1, -1);
        HuWinMesSet(guideWindow, 0x42E, -1, 0x90);
        while (HuWinStatGet(guideWindow) != 0) {
            HuPrcVSleep();
        }
        HuWinAdvanceButtonSet(listWindow, L_JPAD | R_JPAD | L_CBUTTONS | R_CBUTTONS);
        HuWinChoiceWait(listWindow, choice, 0);
        if (HuWinData[listWindow].btn & B_BUTTON) {
            break;
        }
        if (HuWinData[listWindow].btn & A_BUTTON) {
            for (i = 0, current = 0; i < modesel_MusicPageNo; i++) {
                current += modesel_MusicPages[i].count;
            }
            current += HuWinData[listWindow].choiceStart;
            if (prevTrack != current) {
                prevTrack = current;
                HuAudSeqFadeOut(20);
                modesel_PlayerRecordOff();
                HuPrcSleep(10);
                if (bank != modesel_MusicTracks[current].bank) {
                    bank = HuAudBankNext = modesel_MusicTracks[current].bank;
                    HuAudSeqStop();
                    HuAudFXStopAll();
                    HuPrcSleep(10);
                    while (HuSndClose() != 0) {
                        HuPrcVSleep();
                    }
                    HuAudInit();
                }
                modesel_PlayerRecordOn(current & 1);
            } else {
                HuAudSeqFadeOut(20);
                HuPrcSleep(20);
            }
            PlayMusic(modesel_MusicTracks[current].musicId);
        }
        if ((HuWinData[listWindow].btn & L_JPAD) && modesel_MusicPageNo > 0) {
            modesel_MusicPageNo--;
            step = -1;
        } else if ((HuWinData[listWindow].btn & R_JPAD) && modesel_MusicPages[modesel_MusicPageNo + 1].mess != -1) {
            modesel_MusicPageNo++;
            step = 1;
        } else if (HuWinData[listWindow].btn & L_CBUTTONS) {
            if (modesel_MusicPageNo < 2) {
                step = -modesel_MusicPageNo;
                modesel_MusicPageNo = 0;
            } else {
                modesel_MusicPageNo -= 2;
                step = -2;
            }
        } else if (HuWinData[listWindow].btn & R_CBUTTONS) {
            if (modesel_MusicPageNo + 2 >= pageCount) {
                step = pageCount - (s16)(modesel_MusicPageNo + 1);
                modesel_MusicPageNo = pageCount - 1;
            } else {
                modesel_MusicPageNo += 2;
                step = 2;
            }
        }
        if (step != 0) {
            HuWinDispOff(listWindow);
            HuWinDispOff(guideWindow);
            for (i = 0; i < ((step < 0) ? -step : step); i++) {
                Hu3DMotionSet(model, modesel_Motions[19]);
                Hu3DMotionSpeedSet(model, (step < 0) ? -step : step);
                HuAudFXPlay((bank == 1) ? 0xA4 : 0x354);
                if (step > 0) {
                    while (Hu3DMotionTimeGet(model) < Hu3DModelMotionMaxTimeGet(model)) {
                        HuPrcVSleep();
                    }
                } else {
                    Hu3DMotionTimeSet(model, Hu3DModelMotionMaxTimeGet(model));
                    Hu3DMotionAttrChange(model, HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
                    while (Hu3DMotionTimeGet(model) != 0.0f) {
                        HuPrcVSleep();
                    }
                }
            }
            HuWinDispOn(listWindow);
            HuWinDispOn(guideWindow);
            step = 0;
        }
        choice = HuWinData[listWindow].choiceStart;
        if (modesel_MusicPages[modesel_MusicPageNo].count <= choice) {
            choice = HuWinData[listWindow].choiceStart = modesel_MusicPages[modesel_MusicPageNo].count - 1;
        }
    }
    omReverbTypeNext = 5;
    if (current != -1) {
        HuAudSeqFadeOut(20);
        modesel_PlayerRecordOff();
        HuPrcSleep(10);
        if (bank != 1) {
            HuAudBankNext = 1;
            HuAudSeqStop();
            HuAudFXStopAll();
            HuPrcSleep(10);
            while (HuSndClose() != 0) {
                HuPrcVSleep();
            }
            HuAudInit();
            modesel_PlayerRecordOn(0);
        }
        PlayMusic(4);
    }
    HuWinKill(listWindow);
    HuWinKill(guideWindow);
    Hu3DMotionSet(model, modesel_Motions[18]);
    Hu3DMotionTimeSet(model, Hu3DModelMotionMaxTimeGet(model));
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
    Hu3DModelRotSet(model, modesel_ListRot.x, modesel_ListRot.y, modesel_ListRot.z);
    modesel_ListBackF = 1;
    HuAudFXPlay(0xA9);
    modesel_CameraMoveExec(9, 15, 0, modesel_ListMoveCallback);
    while (Hu3DMotionTimeGet(model) != 0.0f) {
        scale += 0.03f;
        Hu3DModelScaleSet(shadow, width, 1.0f, scale);
        HuPrcVSleep();
    }
    Hu3DModelScaleSet(shadow, 1.0f, 1.0f, 1.0f);
    for (i = 1; i < 3; i++) {
        HmfModelData[model].pos.y -= 5.0f;
        HuPrcVSleep();
    }
}

// Takes the record off the Sound Machine.
void modesel_PlayerRecordOff(void) {
    s16 model = modesel_Models[12];
    s16 motion;
    s16 i;
    HmfNodeData *needle;
    HmfNodeData *record;
    f32 needleY;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;

    motion = Hu3DModelMotionGet(model);
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DMotionTrackOff(model, motion, "record", 0x4C, 0x47);
    needle = Hu3DModelObjGroupGet(model, "hari");
    record = Hu3DModelObjGroupGet(model, "record");
    needleY = needle->basePos.y;
    x = record->basePos.x;
    dx = 100.0f - x;
    y = record->basePos.y;
    dy = 140.0f - y;
    z = record->basePos.z;
    dz = -6.0f - z;
    if (HuAudBankNext == 1) {
        HuAudFXPlay(0xC2);
    } else {
        HuAudFXPlay(0x370);
    }
    for (i = 0; i < 11; i++) {
        needle->pos.y = needleY + sindf(i * 9.0f) * 10.0f;
        record->pos.x = x + sindf(i * 9.0f) * dx;
        record->pos.y = y + i / 10.0f * dy;
        record->pos.z = z + sindf(i * 9.0f) * dz;
        if (i > 3) {
            record->baseRot.z = (i - 3) * 12.857142f;
        }
        HuPrcVSleep();
    }
}

// Puts a record on the Sound Machine, with another label for each type.
void modesel_PlayerRecordOn(s16 type) {
    s16 model = modesel_Models[12];
    HmfAnimPlayer *texture;
    s16 i;
    HmfNodeData *needle;
    HmfNodeData *record;
    f32 needleY;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;

    if (type == 0) {
        HmfAnimHide(HmfModelData[model].hmf);
    } else {
        HmfAnimShow(HmfModelData[model].hmf);
        texture = &HmfAnimTbl[modesel_PlayerTexNo];
        if (type == 1) {
            texture->dataNo = modesel_PlayerTexAnim;
        } else {
            texture->dataNo = modesel_PlayerTexNo;
        }
        texture->bankNo = 0;
        texture->attr = 0;
        texture->time = 0;
        texture->frameNo = 0;
    }
    Hu3DModelMotionGet(model);
    needle = Hu3DModelObjGroupGet(model, "hari");
    record = Hu3DModelObjGroupGet(model, "record");
    needleY = needle->basePos.y;
    x = record->basePos.x;
    dx = 100.0f - x;
    y = record->basePos.y;
    dy = 140.0f - y;
    z = record->basePos.z;
    dz = -6.0f - z;
    for (i = 0; i < 11; i++) {
        record->pos.x = x + cosdf(i * 9.0f) * dx;
        record->pos.y = y + (1.0f - i / 10.0f) * dy;
        record->pos.z = z + cosdf(i * 9.0f) * dz;
        if (i < 8) {
            record->baseRot.z = 90.0f - i * 12.857142f;
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 6; i++) {
        needle->pos.y = needleY + cosdf(i * 18.0f) * 10.0f;
        HuPrcVSleep();
    }
    if (HuAudBankNext == 1) {
        HuAudFXPlay(0xC1);
    } else {
        HuAudFXPlay(0x320);
    }
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, 0);
    HuPrcSleep(10);
}

// The Blue Play List: the sounds.
void modesel_SoundListExec(void) {
    s16 model = modesel_Models[15];
    s16 shadow = modesel_Models[17];
    s16 listWindow;
    s16 guideWindow;
    s16 seId;
    s16 window;
    s16 pageCount;
    s16 choice;
    s16 step;
    s16 track;
    s16 i;
    f32 scale;
    f32 width;

    seId = -1;
    if (_CheckFlag(FLAG_CREDITS_SEEN) == 0) {
        modesel_SoundPageTbl[30] = modesel_SoundPageTbl[31] = -1;
    }
    for (i = 1; i < 3; i++) {
        HmfModelData[model].pos.y += 5.0f;
        HuPrcVSleep();
    }
    width = scale = 1.0f;
    Hu3DMotionSet(model, modesel_Motions[15]);
    while (Hu3DMotionTimeGet(model) < 30.0f) {
        scale -= 0.03f;
        Hu3DModelScaleSet(shadow, width, 1.0f, scale);
        HuPrcVSleep();
    }
    modesel_ListBackF = 0;
    modesel_ListModel = model;
    modesel_ListRot.x = HmfModelData[model].rot.x;
    modesel_ListRot.y = HmfModelData[model].rot.y;
    modesel_ListRot.z = HmfModelData[model].rot.z;
    modesel_ListPos.x = HmfModelData[model].pos.x;
    modesel_ListPos.y = HmfModelData[model].pos.y;
    modesel_ListPos.z = HmfModelData[model].pos.z;
    modesel_ListShadow = shadow;
    HuAudFXPlay(0xA4);
    HuAudFXPlay(0xA8);
    modesel_CameraMoveExec(15, 20, 0, modesel_ListMoveCallback);
    listWindow = window = HuWinCreate(160, 32, 128, 170, 0, 0);
    HuWinPadMaskSet(window, 1 << modesel_ControlPort);
    HuWinAttrChange(window, WIN_ATTR_ALT_SOUND | WIN_ATTR_CURSOR_STILL, WIN_ATTR_ALT_SOUND | WIN_ATTR_CURSOR_STILL);
    HuWinData[window].sfxId = -1;
    HuWinBGTPLvlSet(window, 0);
    HuWinMesSpeedSet(window, 0);
    HuWinMesColSet(window, 1);
    HuWinMesPalFirstSet(window, 0xA0, 0xA0, 0x90);
    guideWindow = window = HuWinCreate(160, 172, 128, 36, 0, 0);
    HuWinBGTPLvlSet(window, 0);
    HuWinMesSpeedSet(window, 0);
    HuWinMesColSet(window, 1);
    HuWinMesPalFirstSet(window, 0xA0, 0xA0, 0x90);
    for (pageCount = 0; modesel_SoundPageTbl[pageCount * 2] != -1; pageCount++) {
    }
    choice = 0;
    step = 0;
    HuWinMesSet(listWindow, modesel_SoundPageTbl[modesel_SoundPageNo * 2], -1, -1);
    HuAudSeqFadeOut(20);
    modesel_PlayerRecordOff();
    HuAudBankNext = 0;
    HuPrcSleep(10);
    HuAudSeqStop();
    HuAudFXStopAll();
    HuPrcSleep(10);
    while (HuSndClose() != 0) {
        HuPrcVSleep();
    }
    HuAudInit();
    modesel_PlayerRecordOn(2);
    while (TRUE) {
        HuWinMesSet(listWindow, modesel_SoundPageTbl[modesel_SoundPageNo * 2], -1, -1);
        HuWinMesSet(guideWindow, 0x676, -1, 0x90);
        while (HuWinStatGet(listWindow) != 0) {
            HuPrcVSleep();
        }
        HuWinAdvanceButtonSet(listWindow, L_JPAD | R_JPAD | L_CBUTTONS | R_CBUTTONS);
        HuWinChoiceWait(listWindow, choice, 0);
        if (HuWinData[listWindow].btn & B_BUTTON) {
            break;
        }
        if (HuWinData[listWindow].btn & A_BUTTON) {
            for (i = 0, track = 0; i < modesel_SoundPageNo; i++) {
                track += modesel_SoundPageTbl[i * 2 + 1];
            }
            track += HuWinData[listWindow].choiceStart;
            HuAudFXStopAll();
            seId = HuAudFXPlay(modesel_SoundTbl[track].musicId);
        }
        if ((HuWinData[listWindow].btn & L_JPAD) && modesel_SoundPageNo > 0) {
            modesel_SoundPageNo--;
            step = -1;
        } else if ((HuWinData[listWindow].btn & R_JPAD) && modesel_SoundPageTbl[(modesel_SoundPageNo + 1) * 2] != -1) {
            modesel_SoundPageNo++;
            step = 1;
        } else if (HuWinData[listWindow].btn & L_CBUTTONS) {
            if (modesel_SoundPageNo < 2) {
                step = -modesel_SoundPageNo;
                modesel_SoundPageNo = 0;
            } else {
                modesel_SoundPageNo -= 2;
                step = -2;
            }
        } else if (HuWinData[listWindow].btn & R_CBUTTONS) {
            if (modesel_SoundPageNo + 2 >= pageCount) {
                step = pageCount - (s16)(modesel_SoundPageNo + 1);
                modesel_SoundPageNo = pageCount - 1;
            } else {
                modesel_SoundPageNo += 2;
                step = 2;
            }
        }
        if (step != 0) {
            HuWinDispOff(listWindow);
            HuWinDispOff(guideWindow);
            for (i = 0; i < ((step < 0) ? -step : step); i++) {
                HuAudFXPlay(0x354);
                Hu3DMotionSet(model, modesel_Motions[16]);
                Hu3DMotionSpeedSet(model, (step < 0) ? -step : step);
                if (step > 0) {
                    while (Hu3DMotionTimeGet(model) < Hu3DModelMotionMaxTimeGet(model)) {
                        HuPrcVSleep();
                    }
                } else {
                    Hu3DMotionTimeSet(model, Hu3DModelMotionMaxTimeGet(model));
                    Hu3DMotionAttrChange(model, HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
                    while (Hu3DMotionTimeGet(model) != 0.0f) {
                        HuPrcVSleep();
                    }
                }
            }
            HuWinDispOn(listWindow);
            HuWinDispOn(guideWindow);
            step = 0;
        }
        choice = HuWinData[listWindow].choiceStart;
        if (modesel_SoundPageTbl[modesel_SoundPageNo * 2 + 1] <= choice) {
            choice = HuWinData[listWindow].choiceStart = modesel_SoundPageTbl[modesel_SoundPageNo * 2 + 1] - 1;
        }
    }
    HuAudSeqFadeOut(20);
    if (seId != -1) {
        HuAudFXStop(seId);
    }
    modesel_PlayerRecordOff();
    HuPrcSleep(10);
    HuAudBankNext = 1;
    HuAudSeqStop();
    HuAudFXStopAll();
    HuPrcSleep(10);
    while (HuSndClose() != 0) {
        HuPrcVSleep();
    }
    HuAudInit();
    modesel_PlayerRecordOn(0);
    PlayMusic(4);
    HuWinKill(listWindow);
    HuWinKill(guideWindow);
    Hu3DMotionSet(model, modesel_Motions[15]);
    Hu3DMotionTimeSet(model, Hu3DModelMotionMaxTimeGet(model));
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
    Hu3DModelRotSet(model, modesel_ListRot.x, modesel_ListRot.y, modesel_ListRot.z);
    modesel_ListBackF = 1;
    HuAudFXPlay(0xA9);
    modesel_CameraMoveExec(10, 15, 0, modesel_ListMoveCallback);
    while (Hu3DMotionTimeGet(model) != 0.0f) {
        scale += 0.03f;
        Hu3DModelScaleSet(shadow, width, 1.0f, scale);
        HuPrcVSleep();
    }
    Hu3DModelScaleSet(shadow, 1.0f, 1.0f, 1.0f);
    for (i = 1; i < 3; i++) {
        HmfModelData[model].pos.y -= 5.0f;
        HuPrcVSleep();
    }
}

// Brings the list to the camera while it moves, or puts it back.
void modesel_ListMoveCallback(FrameWork *work) {
    Vec2f screen;
    f32 rate;
    f32 x;
    f32 y;
    f32 z;

    if (work->frame == 0) {
        screen.x = 316.0f;
        screen.y = 208.0f;
        if (modesel_ListBackF == 0) {
            modesel_ScreenToWorld(15, 145.0f, &screen, &work->end);
            work->start.x = HmfModelData[modesel_ListModel].pos.x;
            work->start.y = HmfModelData[modesel_ListModel].pos.y;
            work->start.z = HmfModelData[modesel_ListModel].pos.z;
        } else {
            modesel_ScreenToWorld(15, 145.0f, &screen, &work->start);
            work->end = modesel_ListPos;
        }
    }
    rate = sindf(work->frame * 90.0f / work->count);
    x = rate * (work->end.x - work->start.x) + work->start.x;
    y = rate * (work->end.y - work->start.y) + work->start.y;
    z = rate * (work->end.z - work->start.z) + work->start.z;
    Hu3DModelPosSet(modesel_ListModel, x, y, z);
    Hu3DModelPosSet(modesel_ListShadow, x, 104.0f, z);
    if (modesel_ListBackF == 0) {
        Hu3DModelRotSet(modesel_ListModel, CRot.x, CRot.y, CRot.z);
    }
}

// The Sound Machine: switches between stereo and mono.
void modesel_StereoSwitch(void) {
    s16 model = modesel_Models[12];

    modesel_MonoF ^= 1;
    Hu3DMotionSet(model, modesel_Motions[14]);
    RepeatVibrator(modesel_ControlPort, 5, 0, 5);
    if (modesel_MonoF != 0) {
        _ClearFlag(FLAG_STEREO);
        HuSndMonoSet(1);
        while (Hu3DMotionTimeGet(model) != Hu3DModelMotionMaxTimeGet(model)) {
            HuPrcVSleep();
        }
        Hu3DMotionSet(model, modesel_Motions[13]);
    } else {
        _SetFlag(FLAG_STEREO);
        HuSndMonoSet(0);
        Hu3DMotionTimeSet(model, Hu3DModelMotionMaxTimeGet(model));
        Hu3DMotionAttrChange(model, HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
        while (Hu3DMotionTimeGet(model) != 0.0f) {
            HuPrcVSleep();
        }
        Hu3DMotionSet(model, modesel_Motions[12]);
    }
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
}

// The Credits Machine: it shakes, then the ending starts.
void modesel_CreditsExec(void) {
    f32 x;
    f32 y;
    f32 z;
    s16 model = modesel_Models[8];
    f32 shake = 1.0f;
    s16 i;

    Hu3DMotionSet(model, modesel_Motions[8]);
    Hu3DMotionSpeedSet(modesel_Models[7], 1.0f);
    HuAudFXPlay(0xB9);
    while (Hu3DMotionTimeGet(model) < Hu3DModelMotionMaxTimeGet(model)) {
        HuPrcVSleep();
    }
    HuAudFXPlay(0xBA);
    Hu3DMotionSpeedSet(modesel_Models[7], 3.0f);
    x = HmfModelData[model].pos.x;
    y = HmfModelData[model].pos.y;
    z = HmfModelData[model].pos.z;
    for (i = 0; i < 100; i++) {
        if (!(i & 7)) {
            RepeatVibrator(modesel_ControlPort, 5, 0, 5);
        }
        Hu3DModelPosSet(modesel_Models[7], x + shake, y, z + shake);
        Hu3DModelPosSet(model, x + shake, y, z + shake);
        shake = -shake;
        if (i == 60) {
            HuAudFXFadeOutAll(0x46);
            HuAudSeqFadeOut(80);
            WipeColorSet(255, 255, 255);
            InitFadeOut(0, 40);
        }
        HuPrcVSleep();
    }
    _SetFlag(FLAG_ENDING_REPLAY);
    RepeatVibrator(modesel_ControlPort, 5, 0, 5);
    modesel_ExitReadyF = 1;
    HuPrcSleep(3);
    if (modesel_SettingChangeF != 0) {
        SLSaveSettings();
    }
    omOvlHisChg(0, OVL_MODE_SELECT, 2, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_PAUSE | OM_OVLSTAT_REVERB_5);
    modesel_ExitMode = 2;
    modesel_NextOvl = OVL_ENDING;
    modesel_ExitF = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Motions of the professor at his computer.
void modesel_ProfessorProc(void) {
    s16 model = modesel_Models[23];
    s16 timer = 0;
    s16 state = 0;
    s16 prev;
    f32 speed;

    modesel_ProfessorAskF = 0;
    while (TRUE) {
        prev = modesel_ProfessorAskF;
        HuPrcVSleep();
        if (modesel_ProfessorIdleF == 0) {
            continue;
        }
        if (modesel_OptionChangeF != 0 || prev != modesel_ProfessorAskF) {
            state = 0;
            timer = 0;
        }
        if (timer == 0) {
            timer = (rand8() & 3) * 30 + 30;
            state++;
            if (state > 1) {
                state = 0;
            }
            if (modesel_ProfessorAskF != 0 && modesel_ChoiceNo == 6) {
                if (state == 0) {
                    Hu3DMotionShiftSet(model, modesel_Motions[25], 0, 10, 0);
                    timer = Hu3DMotionMaxTimeGet(modesel_Motions[25]);
                } else {
                    Hu3DMotionShiftSet(model, modesel_Motions[26], 0, 10, 2);
                    timer = -1;
                }
                Hu3DMotionSpeedSet(modesel_Models[21], speed = 0.0f);
                Hu3DMotionSpeedSet(modesel_Models[22], speed);
            } else {
                if (state == 1 && (rand8() & 3) != 0) {
                    state = 0;
                }
                switch (state) {
                    case 0:
                        Hu3DMotionShiftSet(model, modesel_Motions[23], 0, 10, 2);
                        Hu3DMotionSpeedSet(modesel_Models[21], 1.0f);
                        Hu3DMotionSpeedSet(modesel_Models[22], 1.0f);
                        break;
                    case 1:
                        Hu3DMotionShiftSet(model, modesel_Motions[24], 0, 10, 2);
                        Hu3DMotionSpeedSet(modesel_Models[21], 3.0f);
                        Hu3DMotionSpeedSet(modesel_Models[22], 3.0f);
                        break;
                }
            }
        }
        if (timer >= 0) {
            timer--;
        }
    }
}

// The computer of the professor: shows the pages of the records.
void modesel_RecordExec(void) {
    Vec2f panel;
    Vec2f pos;
    f32 hook[4][4];
    s16 model = modesel_Models[23];
    s32 buttons = 0;
    s16 motion;
    s16 frame;
    s16 count;
    s16 page;
    f32 scale;

    modesel_ProfessorIdleF = 0;
    motion = Hu3DModelMotionGet(model);
    Hu3DModelHookSet(modesel_Models[41], model, "item_hook");
    Hu3DMotionAttrChange(modesel_Models[21], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DMotionAttrChange(modesel_Models[22], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DMotionSet(model, modesel_Motions[27]);
    scale = 1.0f;
    count = 0;
    while (Hu3DMotionTimeGet(model) < Hu3DModelMotionMaxTimeGet(model)) {
        frame = Hu3DMotionTimeGet(model);
        if (frame == 40) {
            HuAudFXPlay(0x9F);
            Hu3DModelAttrChange(modesel_Models[41], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(modesel_Models[41], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
            Hu3DModelAttrChange(modesel_Models[22], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        if (frame > 50 && frame < 90) {
            Hu3DModelAttrChange(modesel_Models[41], HU3D_ATTR_HOOK, 0);
            espDispOn(modesel_SheetSpr);
            Hu3DMotionObjMtxGet(model, Hu3DMotionTimeGet(model), "item_hook", hook);
            modesel_HookScreenPosGet(model, &panel, hook);
            espPosSet(modesel_SheetSpr, panel.x, panel.y);
            espScaleSet(modesel_SheetSpr, scale, scale);
            scale += 0.34f;
        }
        if (frame >= 90) {
            pos.x = (160.0f - panel.x) / 5.0f * count + panel.x;
            pos.y = (28.0f - panel.y) / 5.0f * count + panel.y;
            espPosSet(modesel_SheetSpr, pos.x, pos.y);
            count++;
            espScaleSet(modesel_SheetSpr, scale, scale);
            scale += 0.34f;
        }
        HuPrcVSleep();
    }
    espPosSet(modesel_SheetSpr, 160, 28);
    espScaleSet(modesel_SheetSpr, 8.5f, 8.5f);
    HuPrcVSleep();
    page = 0;
    while (TRUE) {
        switch (page) {
            case 0:
                buttons = modesel_RecordPlayCount();
                break;
            case 1:
                buttons = modesel_RecordCharacter();
                break;
            case 2:
                buttons = modesel_RecordTime();
                break;
            case 3:
                buttons = modesel_RecordDriversEd();
                break;
        }
        HuPrcSleep(4);
        if (buttons & B_BUTTON) {
            break;
        }
        if (buttons & L_CBUTTONS) {
            page--;
            if (page < 0) {
                page = (GWMgPlayedCheck(MG_DRIVERS_ED) != 0) ? 3 : 2;
            }
        } else if (buttons & R_CBUTTONS) {
            page++;
            if (GWMgPlayedCheck(MG_DRIVERS_ED) != 0) {
                if (page > 3) {
                    page = 0;
                }
            } else {
                if (page > 2) {
                    page = 0;
                }
            }
        }
    }
    Hu3DMotionTimeSet(model, Hu3DModelMotionMaxTimeGet(model));
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
    while (Hu3DMotionTimeGet(model) != 0.0f) {
        if (Hu3DMotionTimeGet(model) == 40.0f) {
            Hu3DModelAttrChange(modesel_Models[41], HU3D_ATTR_HOOK, 0);
            Hu3DModelAttrChange(modesel_Models[41], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(modesel_Models[22], HU3D_ATTR_DISPOFF, 0);
        }
        if (Hu3DMotionTimeGet(model) == 50.0f) {
            Hu3DModelAttrChange(modesel_Models[41], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
            espDispOff(modesel_SheetSpr);
        }
        if (Hu3DMotionTimeGet(model) > 50.0f) {
            Hu3DModelAttrChange(modesel_Models[41], HU3D_ATTR_HOOK, 0);
            espDispOn(modesel_SheetSpr);
            Hu3DMotionObjMtxGet(model, Hu3DMotionTimeGet(model), "item_hook", hook);
            modesel_HookScreenPosGet(model, &panel, hook);
            espPosSet(modesel_SheetSpr, panel.x, panel.y);
            espScaleSet(modesel_SheetSpr, scale, scale);
            scale -= 0.34f;
        }
        HuPrcVSleep();
    }
    if (motion == modesel_Motions[25] || motion == modesel_Motions[26]) {
        motion = modesel_Motions[23];
    }
    Hu3DMotionShiftSet(model, motion, 0, 10, 2);
    Hu3DMotionAttrChange(modesel_Models[21], HU3D_MOTATTR_PAUSE, 0);
    Hu3DMotionAttrChange(modesel_Models[22], HU3D_MOTATTR_PAUSE, 0);
    modesel_ProfessorIdleF = 1;
}

// Page: how often each board was played.
s32 modesel_RecordPlayCount(void) {
    s16 windows[6];
    char text[6][8];
    char number[8];
    u16 iconAnims[6];
    u16 icons[6];
    s16 anim;
    s16 sprite;
    s32 icon;
    u16 id;
    s16 window;
    s16 pageWindow;
    s16 guideWindow;
    s16 length;
    s16 pos;
    s16 i;
    s16 j;
    s16 k;
    s16 count;
    s16 buttons;
    f32 alpha;

    id = espFileLoad(0x9004E);
    anim = id;
    sprite = InitEspriteSlot(id, 0, 1);
    espPosSet(sprite, 160, 38);
    espTPLvlSet(sprite, 0);
    for (i = 0; i < 6; i++) {
        id = espFileLoad(modesel_RecordBoardFile[i]);
        iconAnims[i] = id;
        id = InitEspriteSlot(id, 0, 1);
        icons[i] = id;
        icon = id;
        espPosSet(icon, 54, i * 23 + 59);
        espTPLvlSet(icon, 0);
    }
    for (i = 0; i < 6; i++) {
        windows[i] = window = HuWinCreate(84, i * 23 + 49, 220, 20, 0, WIN_CREATE_NO_BG);
        HuWinPriSet(window, 5);
        HuWinAttrChange(window, WIN_ATTR_ALT_SOUND | WIN_ATTR_ALT_DIGITS, WIN_ATTR_ALT_SOUND | WIN_ATTR_ALT_DIGITS);
        HuWinBGTPLvlSet(window, 0);
        HuWinMesTPLvlSet(window, 0);
        HuWinMesSpeedSet(window, 0);
        HuWinMesColSet(window, 1);
        HuWinMesPalFirstSet(window, 0xC0, 0xC0, 0xC0);
        count = GwCommon.boardRecord[modesel_RecordBoardOrder[i]].playCount;
        if (count >= 1000) {
            count = 999;
        }
        sprintf(number, "%d", count);
        length = strlen(number);
        for (k = 0, pos = 0; k < 3 - length; k++) {
            text[i][pos++] = 0x1A;
        }
        for (k = 0; k < length; k++) {
            text[i][pos++] = number[k];
        }
        text[i][pos] = 0;
        HuWinInsertMesSet(window, (u32)text[i], 0);
        HuWinMesSet(window, i + 0x52E, -1, -1);
    }
    if (modesel_BowserLandF == 0) {
        espDispOff(icons[5]);
        HuWinDispOff(windows[5]);
    }
    pageWindow = modesel_PageWinCreate(60, 184);
    guideWindow = modesel_BackWinCreate(60, 196);
    HuPrcVSleep();
    HuWinDispOn(pageWindow);
    HuWinDispOn(guideWindow);
    for (i = 0; i < 6; i++) {
        alpha = i * 51.0f;
        espTPLvlSet(sprite, alpha);
        for (j = 0; j < 6; j++) {
            espTPLvlSet(icons[j], alpha);
        }
        for (j = 0; j < 6; j++) {
            HuWinMesTPLvlSet(windows[j], (s16)alpha);
        }
        HuWinMesTPLvlSet(pageWindow, (s16)alpha);
        HuWinMesTPLvlSet(guideWindow, (s16)alpha);
        HuPrcVSleep();
    }
    while (TRUE) {
        buttons = HuPadBtnDown[modesel_ControlPort] & (B_BUTTON | L_CBUTTONS | R_CBUTTONS);
        if (buttons != 0) {
            break;
        }
        if (HuPadStkX[modesel_ControlPort] < -30) {
            buttons = L_CBUTTONS;
            break;
        }
        if (HuPadStkX[modesel_ControlPort] > 30) {
            buttons = R_CBUTTONS;
            break;
        }
        HuPrcVSleep();
    }
    if (buttons & B_BUTTON) {
        HuAudFXPlay(4);
    } else {
        HuAudFXPlay(1);
    }
    for (i = 1; i < 6; i++) {
        alpha = i * -50.0f;
        espTPLvlSet(sprite, alpha);
        for (j = 0; j < 6; j++) {
            espTPLvlSet(icons[j], alpha);
        }
        for (j = 0; j < 6; j++) {
            HuWinMesTPLvlSet(windows[j], (s16)alpha);
        }
        HuWinMesTPLvlSet(pageWindow, (s16)alpha);
        HuWinMesTPLvlSet(guideWindow, (s16)alpha);
        HuPrcVSleep();
    }
    espKill(sprite);
    SprAnimKill(anim);
    for (i = 0; i < 6; i++) {
        HuWinKill(windows[i]);
        espKill(icons[i]);
        SprAnimKill(iconAnims[i]);
    }
    HuWinKill(pageWindow);
    HuWinKill(guideWindow);
    return buttons;
}

// Page: how often each character won on each board.
s32 modesel_RecordCharacter(void) {
    s16 windows[6];
    s16 boardAnims[7];
    s16 iconAnims[6];
    s16 boards[7];
    s16 icons[6];
    char text[8][32];
    char number[8];
    s16 anim;
    s16 sprite;
    s16 icon;
    s16 id;
    s16 window;
    s16 pageWindow;
    s16 guideWindow;
    s16 length;
    s16 total;
    s16 pos;
    s16 i;
    s16 j;
    s16 k;
    s16 count;
    s16 buttons;
    f32 alpha;

    id = espFileLoad(0x9004F);
    anim = id;
    sprite = InitEspriteSlot(id, 0, 1);
    espPosSet(sprite, 160, 38);
    espTPLvlSet(sprite, 0);
    for (i = 0; i < 7; i++) {
        id = espFileLoad(modesel_RecordBoardFile[i]);
        boardAnims[i] = id;
        icon = InitEspriteSlot(id, 0, 1);
        boards[i] = icon;
        espPosSet(icon, i * 30 + 82, 58);
        espTPLvlSet(icon, 0);
    }
    espPosSet(icon, 272, 58);
    for (i = 0; i < 6; i++) {
        id = espFileLoad(modesel_RecordFaceFile[i]);
        iconAnims[i] = id;
        icon = InitEspriteSlot(id, 0, 1);
        icons[i] = icon;
        espPosSet(icon, 47, i * 20 + 76);
        espTPLvlSet(icon, 0);
    }
    for (i = 0; i < 6; i++) {
        windows[i] = window = HuWinCreate(62, i * 20 + 66, 230, 22, 0, WIN_CREATE_NO_BG);
        HuWinPriSet(window, 5);
        HuWinAttrChange(window, WIN_ATTR_ALT_SOUND | WIN_ATTR_ALT_DIGITS, WIN_ATTR_ALT_SOUND | WIN_ATTR_ALT_DIGITS);
        HuWinBGTPLvlSet(window, 0);
        HuWinMesTPLvlSet(window, 0);
        HuWinMesSpeedSet(window, 0);
        HuWinMesColSet(window, 1);
        HuWinMesPalSet(window, 4, 0, 160, 0);
        HuWinMesPalFirstSet(window, 0xC0, 0xC0, 0xC0);
        total = 0;
        pos = 0;
        for (j = 0; j < 7; j++) {
            if (j != 6) {
                if (j == 5 && modesel_BowserLandF == 0) {
                    sprintf(number, "  ");
                } else {
                    text[i][pos++] = (j & 1) ? 4 : 2;
                    count = GwCommon.boardRecord[modesel_RecordBoardOrder[j]].characterCount[i];
                    if (count >= 100) {
                        count = 99;
                    }
                    total += count;
                    sprintf(number, "%d", count);
                }
            } else {
                text[i][pos++] = 0x1A;
                text[i][pos++] = 5;
                sprintf(number, "%d", total);
            }
            length = strlen(number);
            for (k = 0; k < 3 - length; k++) {
                text[i][pos++] = 0x1A;
            }
            for (k = 0; k < length; k++) {
                text[i][pos++] = number[k];
            }
        }
        text[i][pos] = 0;
        HuWinMesSet(window, (u32)text[i], -1, -1);
    }
    pageWindow = modesel_PageWinCreate(60, 184);
    guideWindow = modesel_BackWinCreate(60, 196);
    if (modesel_BowserLandF == 0) {
        espDispOff(boards[5]);
    }
    HuPrcVSleep();
    HuWinDispOn(pageWindow);
    HuWinDispOn(guideWindow);
    for (i = 0; i < 6; i++) {
        alpha = i * 51.0f;
        espTPLvlSet(sprite, alpha);
        for (j = 0; j < 7; j++) {
            espTPLvlSet(boards[j], alpha);
        }
        for (j = 0; j < 6; j++) {
            espTPLvlSet(icons[j], alpha);
        }
        for (j = 0; j < 6; j++) {
            HuWinMesTPLvlSet(windows[j], (s16)alpha);
        }
        HuWinMesTPLvlSet(pageWindow, (s16)alpha);
        HuWinMesTPLvlSet(guideWindow, (s16)alpha);
        HuPrcVSleep();
    }
    while (TRUE) {
        buttons = HuPadBtnDown[modesel_ControlPort] & (B_BUTTON | L_CBUTTONS | R_CBUTTONS);
        if (buttons != 0) {
            break;
        }
        if (HuPadStkX[modesel_ControlPort] < -30) {
            buttons = L_CBUTTONS;
            break;
        }
        if (HuPadStkX[modesel_ControlPort] > 30) {
            buttons = R_CBUTTONS;
            break;
        }
        HuPrcVSleep();
    }
    if (buttons & B_BUTTON) {
        HuAudFXPlay(4);
    } else {
        HuAudFXPlay(1);
    }
    for (i = 1; i < 6; i++) {
        alpha = i * -50.0f;
        espTPLvlSet(sprite, alpha);
        for (j = 0; j < 7; j++) {
            espTPLvlSet(boards[j], alpha);
        }
        for (j = 0; j < 6; j++) {
            espTPLvlSet(icons[j], alpha);
        }
        for (j = 0; j < 6; j++) {
            HuWinMesTPLvlSet(windows[j], (s16)alpha);
        }
        HuWinMesTPLvlSet(pageWindow, (s16)alpha);
        HuWinMesTPLvlSet(guideWindow, (s16)alpha);
        HuPrcVSleep();
    }
    espKill(sprite);
    SprAnimKill(anim);
    for (i = 0; i < 6; i++) {
        HuWinKill(windows[i]);
        espKill(icons[i]);
        SprAnimKill(iconAnims[i]);
    }
    for (i = 0; i < 7; i++) {
        espKill(boards[i]);
        SprAnimKill(boardAnims[i]);
    }
    HuWinKill(pageWindow);
    HuWinKill(guideWindow);
    return buttons;
}

// Page: records of the minigames.
s32 modesel_RecordTime(void) {
    s16 windows[7];
    char text[21][32];
    s16 anim;
    s16 sprite;
    s16 window;
    s16 pageWindow;
    s16 guideWindow;
    s16 record;
    s16 value;
    s16 rest;
    s16 i;
    s16 j;
    s16 buttons;
    f32 alpha;

    anim = espFileLoad(0x90052);
    sprite = InitEspriteSlot(anim, 0, 1);
    espPosSet(sprite, 160, 38);
    espTPLvlSet(sprite, 0);
    for (i = 0; i < 7; i++) {
        windows[i] = window = HuWinCreate(54, i * 17 + 58, 260, 22, 0, WIN_CREATE_NO_BG);
        HuWinAttrChange(window, WIN_ATTR_ALT_SOUND | WIN_ATTR_ALT_DIGITS, WIN_ATTR_ALT_SOUND | WIN_ATTR_ALT_DIGITS);
        HuWinPriSet(window, 5);
        HuWinBGTPLvlSet(window, 0);
        HuWinMesTPLvlSet(window, 0);
        HuWinMesSpeedSet(window, 0);
        HuWinMesColSet(window, 1);
        HuWinMesPalSet(window, 4, 0, 160, 0);
        HuWinMesPalFirstSet(window, 0xC0, 0xC0, 0xC0);
        if (GWMgUnlockCheck(modesel_RecordTimeTbl[i]) == 0) {
            HuWinMesSet(window, 0x3A2, -1, -1);
        } else {
            switch (i) {
                case 0:
                    record = GWMgRecordGet(1);
                    SHOW_TIME(3600, 60);
                    break;
                case 1:
                    record = GWMgRecordGet(2);
                    SHOW_TIME(3600, 60);
                    break;
                case 2:
                    record = GWMgRecordGet(3);
                    SHOW_TIME(3600, 60);
                    break;
                case 3:
                    record = GWMgRecordGet(4);
                    if (record == 0) {
                        record = 0x1400;
                    }
                    value = record >> 8;
                    sprintf(text[i * 3], "\x05%d\x05", value);
                    HuWinInsertMesSet(window, (u32)text[i * 3], 0);
                    value = record & 0xFF;
                    sprintf(text[i * 3 + 1], "\x05%02d\x05", value);
                    HuWinInsertMesSet(window, (u32)text[i * 3 + 1], 1);
                    break;
                case 4:
                    record = GWMgRecordGet(5);
                    SHOW_TIME(1800, 30);
                    break;
                case 5:
                    record = GWMgRecordGet(6);
                    SHOW_TIME(1800, 30);
                    break;
                case 6:
                    record = GWMgRecordGet(7);
                    SHOW_TIME(1800, 30);
                    break;
            }
            HuWinMesSet(window, i + 0x3A3, -1, -1);
        }
    }
    pageWindow = modesel_PageWinCreate(60, 184);
    guideWindow = modesel_BackWinCreate(60, 196);
    HuPrcVSleep();
    HuWinDispOn(pageWindow);
    HuWinDispOn(guideWindow);
    for (i = 0; i < 6; i++) {
        alpha = i * 51.0f;
        espTPLvlSet(sprite, alpha);
        for (j = 0; j < 7; j++) {
            HuWinMesTPLvlSet(windows[j], (s16)alpha);
        }
        HuWinMesTPLvlSet(pageWindow, (s16)alpha);
        HuWinMesTPLvlSet(guideWindow, (s16)alpha);
        HuPrcVSleep();
    }
    while (TRUE) {
        buttons = HuPadBtnDown[modesel_ControlPort] & (B_BUTTON | L_CBUTTONS | R_CBUTTONS);
        if (buttons != 0) {
            break;
        }
        if (HuPadStkX[modesel_ControlPort] < -30) {
            buttons = L_CBUTTONS;
            break;
        }
        if (HuPadStkX[modesel_ControlPort] > 30) {
            buttons = R_CBUTTONS;
            break;
        }
        HuPrcVSleep();
    }
    if (buttons & B_BUTTON) {
        HuAudFXPlay(4);
    } else {
        HuAudFXPlay(1);
    }
    for (i = 1; i < 6; i++) {
        alpha = i * -50.0f;
        espTPLvlSet(sprite, alpha);
        for (j = 0; j < 7; j++) {
            HuWinMesTPLvlSet(windows[j], (s16)alpha);
        }
        HuWinMesTPLvlSet(pageWindow, (s16)alpha);
        HuWinMesTPLvlSet(guideWindow, (s16)alpha);
        HuPrcVSleep();
    }
    espKill(sprite);
    SprAnimKill(anim);
    for (i = 0; i < 7; i++) {
        HuWinKill(windows[i]);
    }
    HuWinKill(pageWindow);
    HuWinKill(guideWindow);
    return buttons;
}

// Page: records of the five courses of Driver's Ed.
s32 modesel_RecordDriversEd(void) {
    s16 windows[5];
    char text[15][32];
    s16 anim;
    s16 sprite;
    s16 window;
    s16 pageWindow;
    s16 guideWindow;
    s16 record;
    s16 value;
    s16 i;
    s16 j;
    s16 buttons;
    f32 alpha;

    anim = espFileLoad(0x90053);
    sprite = InitEspriteSlot(anim, 0, 1);
    espPosSet(sprite, 160, 38);
    espTPLvlSet(sprite, 0);
    for (i = 0; i < 5; i++) {
        windows[i] = window = HuWinCreate(35, i * 20 + 58, 250, 22, 0, WIN_CREATE_NO_BG);
        HuWinPriSet(window, 5);
        HuWinAttrChange(window, WIN_ATTR_ALT_SOUND | WIN_ATTR_ALT_DIGITS, WIN_ATTR_ALT_SOUND | WIN_ATTR_ALT_DIGITS);
        HuWinBGTPLvlSet(window, 0);
        HuWinMesTPLvlSet(window, 0);
        HuWinMesSpeedSet(window, 0);
        HuWinMesColSet(window, 1);
        HuWinMesPalSet(window, 4, 0, 160, 0);
        HuWinMesPalFirstSet(window, 0xC0, 0xC0, 0xC0);
        record = GWMgRecordGet(i + 8);
        value = record == 0;
        sprintf(text[i * 3], "\x05%d\x05", value);
        HuWinInsertMesSet(window, (u32)text[i * 3], 0);
        value = (record >> 12) * 10 + ((record & 0xF00) >> 8);
        sprintf(text[i * 3 + 1], "\x05%02d\x05", value);
        HuWinInsertMesSet(window, (u32)text[i * 3 + 1], 1);
        value = ((record & 0xF0) >> 4) * 10 + (record & 0xF);
        sprintf(text[i * 3 + 2], "\x05%02d\x05", value);
        HuWinInsertMesSet(window, (u32)text[i * 3 + 2], 2);
        HuWinMesSet(window, i + 0x3AA, -1, -1);
    }
    pageWindow = modesel_PageWinCreate(60, 184);
    guideWindow = modesel_BackWinCreate(60, 196);
    HuPrcVSleep();
    HuWinDispOn(pageWindow);
    HuWinDispOn(guideWindow);
    for (i = 0; i < 6; i++) {
        alpha = i * 51.0f;
        espTPLvlSet(sprite, alpha);
        for (j = 0; j < 5; j++) {
            HuWinMesTPLvlSet(windows[j], (s16)alpha);
        }
        HuWinMesTPLvlSet(pageWindow, (s16)alpha);
        HuWinMesTPLvlSet(guideWindow, (s16)alpha);
        HuPrcVSleep();
    }
    while (TRUE) {
        buttons = HuPadBtnDown[modesel_ControlPort] & (B_BUTTON | L_CBUTTONS | R_CBUTTONS);
        if (buttons != 0) {
            break;
        }
        if (HuPadStkX[modesel_ControlPort] < -30) {
            buttons = L_CBUTTONS;
            break;
        }
        if (HuPadStkX[modesel_ControlPort] > 30) {
            buttons = R_CBUTTONS;
            break;
        }
        HuPrcVSleep();
    }
    if (buttons & B_BUTTON) {
        HuAudFXPlay(4);
    } else {
        HuAudFXPlay(1);
    }
    for (i = 1; i < 6; i++) {
        alpha = i * -50.0f;
        espTPLvlSet(sprite, alpha);
        for (j = 0; j < 5; j++) {
            HuWinMesTPLvlSet(windows[j], (s16)alpha);
        }
        HuWinMesTPLvlSet(pageWindow, (s16)alpha);
        HuWinMesTPLvlSet(guideWindow, (s16)alpha);
        HuPrcVSleep();
    }
    espKill(sprite);
    SprAnimKill(anim);
    for (i = 0; i < 5; i++) {
        HuWinKill(windows[i]);
    }
    HuWinKill(pageWindow);
    HuWinKill(guideWindow);
    return buttons;
}

// Creates the line that tells how to turn the page.
s16 modesel_PageWinCreate(s16 x, s16 y) {
    s16 window;

    window = HuWinCreate(x, y, 200, 32, 0, WIN_CREATE_NO_BG);
    HuWinPriSet(window, 5);
    HuWinAttrChange(window, WIN_ATTR_ALT_SOUND, WIN_ATTR_ALT_SOUND);
    HuWinMesTPLvlSet(window, 0);
    HuWinBGTPLvlSet(window, 0);
    HuWinDispOff(window);
    HuWinMesSpeedSet(window, 0);
    HuWinMesColSet(window, 1);
    HuWinMesPalFirstSet(window, 0xC0, 0xC0, 0xC0);
    HuWinMesSet(window, 0x534, -2, -1);
    return window;
}

// Creates the line that tells how to go back.
s16 modesel_BackWinCreate(s16 x, s16 y) {
    s16 window;

    window = HuWinCreate(x, y, 200, 20, 0, WIN_CREATE_NO_BG);
    HuWinPriSet(window, 5);
    HuWinAttrChange(window, WIN_ATTR_ALT_SOUND, WIN_ATTR_ALT_SOUND);
    HuWinDispOff(window);
    HuWinMesTPLvlSet(window, 0);
    HuWinBGTPLvlSet(window, 0);
    HuWinMesSpeedSet(window, 0);
    HuWinMesColSet(window, 1);
    HuWinMesPalFirstSet(window, 0xC0, 0xC0, 0xC0);
    HuWinMesSet(window, 0x535, -2, -1);
    return window;
}

// Motions of the assistant at the trash compactor.
void modesel_AssistantProc(void) {
    s16 model = modesel_Models[32];
    s16 prev;
    HmfNodeData *head;

    while (TRUE) {
        prev = modesel_AssistantAskF;
        HuPrcVSleep();
        if (modesel_AssistantIdleF != 0 && modesel_OptionChangeF != 0) {
            if (modesel_SelectNo == 6 && modesel_ChoiceNo == modesel_SelectNo) {
                Hu3DMotionShiftSet(model, modesel_Motions[34], 0, 10, 2);
            } else {
                Hu3DMotionShiftSet(model, modesel_Motions[32], 0, 10, 2);
            }
        }
        if (prev != modesel_AssistantAskF) {
            if (modesel_AssistantAskF != 0) {
                Hu3DMotionShiftSet(model, modesel_Motions[32], 0, 10, 2);
                Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                Hu3DMotionTrackOff(model, modesel_Motions[32], "c168_000-atama", 0x4C, 0x45);
                Hu3DMotionTrackOff(model, modesel_Motions[32], "c168_000-atama", 0x4C, 0x46);
                head = Hu3DModelObjGroupGet(model, "c168_000-atama");
                head->baseRot.y = 13.0f;
                head->baseRot.x = -10.0f;
            } else {
                Hu3DMotionTrackOn(model, modesel_Motions[32], "c168_000-atama", 0x4C, 0x45);
                Hu3DMotionTrackOn(model, modesel_Motions[32], "c168_000-atama", 0x4C, 0x46);
                Hu3DMotionShiftSet(model, modesel_Motions[34], 0, 10, 2);
            }
        }
    }
}

// The Trash Compactor: the professor throws the data sheet to the assistant, who jumps on the machine and lets it fall in.
void modesel_EraseExec(void) {
    f32 hook[4][4];
    Vec start;
    Vec end;
    Vec pos;
    s16 thrower = modesel_Models[23];
    s16 model = modesel_Models[32];
    s16 i;
    s16 count;
    f32 angle;
    f32 rotY;
    f32 baseRot;
    f32 baseY;
    f32 offset;
    f32 scale;

    modesel_ProfessorIdleF = 0;
    modesel_AssistantIdleF = 0;
    modesel_CameraMoveExec(17, 10, 1, (void *)-1);
    Hu3DModelHookSet(modesel_Models[41], thrower, "item_hook");
    Hu3DModelHookSet(modesel_Models[42], thrower, "item_hook");
    Hu3DMotionAttrChange(modesel_Models[21], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DMotionAttrChange(modesel_Models[22], HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
    Hu3DMotionShiftSet(thrower, modesel_Motions[28], 0, 5, 0);
    for (i = 0; i < 35; i++) {
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(modesel_Models[41], HU3D_ATTR_DISPOFF | HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    Hu3DModelAttrChange(modesel_Models[22], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    HuAudFXPlay(0xB4);
    for (i = 0; i < 30; i++) {
        HuPrcVSleep();
    }
    HuAudFXPlay(0xB4);
    Hu3DModelAttrChange(modesel_Models[41], HU3D_ATTR_DISPOFF | HU3D_ATTR_HOOK, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(modesel_Models[42], HU3D_ATTR_DISPOFF | HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    while (Hu3DMotionTimeGet(thrower) < Hu3DModelMotionMaxTimeGet(thrower)) {
        HuPrcVSleep();
    }
    HuWinMesClear(modesel_OptionWin);
    HuWinPortraitOpen(modesel_OptionWin);
    i = modesel_MesExec(modesel_OptionWin, 0x4F8, 0);
    if (i == -1 || i == 0) {
        HuWinDispOff(modesel_OptionWin);
        Hu3DMotionShiftSet(thrower, modesel_Motions[30], 0, 5, 0);
        for (i = 0; i < 19; i++) {
            HuPrcVSleep();
        }
        HuAudFXPlay(0xB5);
        Hu3DMotionObjMtxGet(thrower, 38, "item_hook", hook);
        modesel_HookPosGet(thrower, &start, hook);
        Hu3DModelAttrChange(modesel_Models[42], HU3D_ATTR_HOOK, 0);
        Hu3DMotionShiftSet(thrower, modesel_Motions[23], 0, 5, 2);
        Hu3DMotionShiftSet(model, modesel_Motions[36], 0, 10, 0);
        HmfModelData[model].nextMotionSpeed = 4.0f;
        end.x = 2229.0f;
        end.y = HmfModelData[modesel_Models[12]].pos.y + 20.0f;
        end.z = 989.0f;
        angle = HmfModelData[modesel_Models[42]].rot.x;
        for (i = 0; i < 25; i++) {
            pos.x = (end.x - start.x) / 20.0f * i + start.x;
            pos.y = (end.y - start.y) / 20.0f * i + start.y;
            pos.y = sindf(i * 9.0f) * 150.0f + pos.y;
            if (pos.y < end.y) {
                pos.y = end.y;
            }
            pos.z = (end.z - start.z) / 20.0f * i + start.z;
            Hu3DModelPosSet(modesel_Models[42], pos.x, pos.y, pos.z);
            angle += 20.0f;
            if (angle > 360.0f) {
                angle -= 360.0f;
            }
            HmfModelData[modesel_Models[42]].rot.x = angle;
            HuPrcVSleep();
        }
        HuPrcSleep(30);
        Hu3DMotionShiftSet(thrower, modesel_Motions[30], 45, 15, 0);
        Hu3DModelAttrChange(modesel_Models[41], HU3D_ATTR_DISPOFF | HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
        HuAudFXPlay(0xBE);
        for (i = 0; i < 50; i++) {
            HuPrcVSleep();
        }
        Hu3DMotionAttrChange(thrower, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
        HuWinMesClear(modesel_OptionWin);
        HuWinPortraitOpen(modesel_OptionWin);
        HuWinMesSet(modesel_OptionWin, 0x4F9, -1, -1);
        HmfModelData[model].nextMotionSpeed = 1.0f;
        Hu3DMotionShiftSet(model, modesel_Motions[32], 0, 10, 2);
        while (HuWinStatGet(modesel_OptionWin) != 0) {
            HuPrcVSleep();
        }
        Hu3DMotionAttrChange(thrower, HU3D_MOTATTR_PAUSE, 0);
        while (Hu3DMotionTimeGet(thrower) < 190.0f) {
            HuPrcVSleep();
        }
        Hu3DModelAttrChange(modesel_Models[22], HU3D_ATTR_DISPOFF, 0);
        HuWinDispOff(modesel_OptionWin);
        modesel_EraseEnd(0);
        return;
    }
    HuWinDispOff(modesel_OptionWin);
    Hu3DMotionSet(thrower, modesel_Motions[29]);
    Hu3DMotionSet(model, modesel_Motions[39]);
    Hu3DMotionObjMtxGet(thrower, 40, "item_hook", hook);
    modesel_HookPosGet(thrower, &start, hook);
    Hu3DMotionObjMtxGet(model, 50, "item_hook", hook);
    modesel_HookPosGet(model, &end, hook);
    for (i = 0; i < 20; i++) {
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(modesel_Models[42], HU3D_ATTR_HOOK, 0);
    angle = HmfModelData[modesel_Models[42]].rot.x;
    HuAudFXPlay(0xA0);
    for (i = 0; i < 15; i++) {
        pos.x = (end.x - start.x) / 15.0f * i + start.x;
        pos.y = (end.y - start.y) / 15.0f * i + start.y;
        pos.y = sindf(i * 12.0f) * 150.0f + pos.y;
        pos.z = (end.z - start.z) / 15.0f * i + start.z;
        Hu3DModelPosSet(modesel_Models[42], pos.x, pos.y, pos.z);
        angle += 20.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        HmfModelData[modesel_Models[42]].rot.x = angle;
        HuPrcVSleep();
    }
    Hu3DModelHookSet(modesel_Models[42], model, "item_hook");
    Hu3DMotionShiftSet(thrower, modesel_Motions[23], 0, 5, 0);
    Hu3DModelAttrChange(modesel_Models[42], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_REV, HU3D_MOTATTR_REV);
    while (Hu3DMotionTimeGet(model) > 0.0f) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, modesel_Motions[32], 0, 5, 2);
    modesel_AssistantPos.x = start.x = HmfModelData[model].pos.x;
    modesel_AssistantPos.y = start.y = HmfModelData[model].pos.y;
    modesel_AssistantPos.z = start.z = HmfModelData[model].pos.z;
    end.x = 1953.0f;
    end.y = 0.0f;
    end.z = 1218.0f;
    for (i = 0; i < 6; i++) {
        pos.x = (end.x - start.x) / 5.0f * i + start.x;
        pos.y = (end.y - start.y) / 5.0f * i + start.y;
        pos.y = sindf(i * 36.0f) * 10.0f + pos.y;
        pos.z = (end.z - start.z) / 5.0f * i + start.z;
        Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
        Hu3DModelPosSet(modesel_Models[40], pos.x, 0.0f, pos.z);
        HuPrcVSleep();
    }
    HuAudFXPlay(0xA1);
    Hu3DMotionSet(modesel_Models[10], modesel_Motions[10]);
    Hu3DMotionSpeedSet(modesel_Models[10], 2.0f);
    HuWinMesClear(modesel_OptionWin);
    HuWinPortraitOpen(modesel_OptionWin);
    HuWinMesSet(modesel_OptionWin, 0x4FA, -1, -1);
    while (TRUE) {
        if (HuPadBtnDown[modesel_ControlPort] & B_BUTTON) {
            Hu3DMotionShiftSet(model, modesel_Motions[36], 0, 5, 0);
            HuPrcSleep(10);
            HuWinMesSet(modesel_OptionWin, 0x4FB, -1, -1);
            while (HuWinStatGet(modesel_OptionWin) != 0) {
                HuPrcVSleep();
            }
            HuWinDispOff(modesel_OptionWin);
            Hu3DMotionShiftSet(thrower, modesel_Motions[26], 0, 20, 2);
            HuWinMesClear(modesel_OptionWin);
            HuWinPortraitOpen(modesel_OptionWin);
            HuWinMesSet(modesel_OptionWin, 0x4FC, -1, -1);
            while (HuWinStatGet(modesel_OptionWin) != 0) {
                HuPrcVSleep();
            }
            HuAudFXPlay(0xBE);
            Hu3DMotionShiftSet(thrower, modesel_Motions[30], 45, 15, 0);
            Hu3DModelAttrChange(modesel_Models[41], HU3D_ATTR_DISPOFF | HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
            HuPrcSleep(50);
            Hu3DMotionAttrChange(thrower, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
            HuWinMesSet(modesel_OptionWin, 0x4FD, -1, -1);
            while (HuWinStatGet(modesel_OptionWin) != 0) {
                HuPrcVSleep();
            }
            Hu3DMotionAttrChange(thrower, HU3D_MOTATTR_PAUSE, 0);
            HuWinDispOff(modesel_OptionWin);
            modesel_EraseEnd(1);
            return;
        }
        if (HuPadBtnDown[modesel_ControlPort] & START_BUTTON) {
            break;
        }
        HuPrcVSleep();
    }
    HuWinDispOff(modesel_OptionWin);
    start.x = HmfModelData[model].pos.x;
    start.y = HmfModelData[model].pos.y;
    start.z = HmfModelData[model].pos.z;
    baseRot = HmfModelData[model].rot.y;
    modesel_CameraSet(17);
    HuAudFXPlay(0xA2);
    Hu3DModelAttrChange(modesel_Models[42], HU3D_ATTR_HOOK, HU3D_ATTR_HOOK);
    rotY = HmfModelData[model].rot.y;
    for (count = 0; count < 1; count++) {
        Hu3DMotionSet(model, modesel_Motions[37]);
        scale = 1.0f;
        HmfModelData[model].rot.y = rotY;
        for (i = 0; i < 11; i++) {
            Hu3DModelPosSet(model, start.x, sindf(i * 9.0f) * 200.0f + start.y, start.z);
            scale -= 0.05f;
            Hu3DModelScaleSet(modesel_Models[40], scale, 1.0f, scale);
            if (i == 5) {
                Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
            }
            if (i < 5) {
                HmfModelData[model].rot.y += 18.0f;
            }
            HuPrcVSleep();
        }
    }
    modesel_CameraSet(17);
    HuPrcSleep(3);
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, 0);
    Hu3DMotionObjMtxGet(model, 15, "item_hook", hook);
    modesel_HookPosGet(model, &end, hook);
    Hu3DModelAttrChange(modesel_Models[42], HU3D_ATTR_HOOK, 0);
    pos.x = 1914.0f;
    pos.y = 50.0f;
    pos.z = 1316.0f;
    for (i = 0; i < 4; i++) {
        Hu3DModelPosSet(modesel_Models[42], (pos.x - end.x) / 3.0f * i + end.x, (pos.y - end.y) / 3.0f * i + end.y, (pos.z - end.z) / 3.0f * i + end.z);
        HuPrcVSleep();
    }
    angle = 30.0f;
    count = 0;
    baseY = HmfModelData[modesel_Models[10]].pos.y;
    HuAudFXPlay(0xA3);
    RepeatVibrator(modesel_ControlPort, 20, 0, 20);
    for (i = 0; i < 4; i++) {
        if (i == 2) {
            Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, HU3D_MOTATTR_PAUSE);
        }
        offset = sindf(count * 36.0f) * angle;
        HmfModelData[modesel_Models[10]].pos.y = (offset < 0.0f) ? baseY - offset : baseY + offset;
        HmfModelData[modesel_Models[10]].rot.x = -sindf(count++ * 36.0f) * angle;
        angle -= 2.0f;
        if (angle < 0.0f) {
            break;
        }
        count++;
        HuPrcVSleep();
    }
    HuAudFXPlay(0xB6);
    modesel_CameraSet(17);
    Hu3DMotionSet(modesel_Models[10], modesel_Motions[11]);
    HuAudFXPlay(0xB7);
    WipeColorSet(255, 255, 255);
    InitFadeOut(0, 40);
    modesel_ExitReadyF = 1;
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, 0);
    end.x = modesel_AssistantPos.x;
    end.y = modesel_AssistantPos.y;
    end.z = modesel_AssistantPos.z;
    for (i = 0; i < 16; i++) {
        pos.x = (end.x - start.x) / 15.0f * i + start.x;
        pos.z = (end.z - start.z) / 15.0f * i + start.z;
        Hu3DModelPosSet(model, pos.x, sindf(i * 6.0f + 90.0f) * 200.0f + start.y, pos.z);
        if (i == 5) {
            Hu3DMotionAttrChange(model, HU3D_MOTATTR_PAUSE, 0);
        }
        HmfModelData[model].rot.y -= 6.0f;
        Hu3DModelPosSet(modesel_Models[40], pos.x, 0.0f, pos.z);
        scale += 0.033333335f;
        Hu3DModelScaleSet(modesel_Models[40], scale, 1.0f, scale);
        offset = sindf(count * 36.0f) * angle;
        HmfModelData[modesel_Models[10]].pos.y = (offset < 0.0f) ? baseY - offset : baseY + offset;
        HmfModelData[modesel_Models[10]].rot.x = -sindf(count++ * 36.0f) * angle;
        angle -= 2.0f;
        if (angle < 0.0f) {
            angle = 0.0f;
        }
        HuPrcVSleep();
    }
    HmfModelData[modesel_Models[10]].rot.x = 0.0f;
    HmfModelData[modesel_Models[10]].pos.y = baseY;
    HmfModelData[model].rot.y = baseRot;
    Hu3DModelScaleSet(modesel_Models[40], 1.0f, 1.0f, 1.0f);
    Hu3DMotionShiftSet(model, modesel_Motions[34], 0, 5, 2);
    HuAudSeqFadeOut(20);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    SLInitData();
    modesel_ExitMode = 0;
    modesel_NextOvl = 0;
    modesel_ExitF = 1;
    modesel_EraseEnd(0);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Ends this scene. With jump the assistant first comes down from the machine.
void modesel_EraseEnd(s32 jump) {
    Vec start;
    Vec end;
    Vec pos;
    s16 model = modesel_Models[32];
    s16 i;

    Hu3DModelAttrChange(modesel_Models[42], HU3D_ATTR_DISPOFF | HU3D_ATTR_HOOK, HU3D_ATTR_DISPOFF);
    Hu3DMotionShiftSet(model, modesel_Motions[34], 0, 5, 2);
    if (jump != 0) {
        Hu3DMotionSet(modesel_Models[10], modesel_Motions[11]);
        HuAudFXPlay(0xB7);
        start.x = HmfModelData[model].pos.x;
        start.y = HmfModelData[model].pos.y;
        start.z = HmfModelData[model].pos.z;
        end.x = modesel_AssistantPos.x;
        end.y = modesel_AssistantPos.y;
        end.z = modesel_AssistantPos.z;
        for (i = 0; i < 6; i++) {
            pos.x = (end.x - start.x) / 5.0f * i + start.x;
            pos.y = (end.y - start.y) / 5.0f * i + start.y;
            pos.y = sindf(i * 36.0f) * 10.0f + pos.y;
            pos.z = (end.z - start.z) / 5.0f * i + start.z;
            Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
            Hu3DModelPosSet(modesel_Models[40], pos.x, 0.0f, pos.z);
            HuPrcVSleep();
        }
    }
    modesel_CameraMoveExec(16, 10, 1, (void *)-1);
    modesel_ProfessorIdleF = 1;
    modesel_AssistantIdleF = 1;
    Hu3DModelAttrChange(modesel_Models[41], HU3D_ATTR_DISPOFF | HU3D_ATTR_HOOK, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrChange(modesel_Models[22], HU3D_ATTR_DISPOFF, 0);
    Hu3DMotionAttrChange(modesel_Models[21], HU3D_MOTATTR_PAUSE, 0);
    Hu3DMotionAttrChange(modesel_Models[22], HU3D_MOTATTR_PAUSE, 0);
}

// Counts the minigames of each kind that can be played.
void modesel_GamesCount(void) {
    s16 i;
    s16 type;

    for (i = 0; i < 9; i++) {
        modesel_TypeToBuyCount[i] = modesel_TypeTotal[i] = modesel_TypeBoughtCount[i] = 0;
    }
    modesel_GameToBuyCount = modesel_GameBoughtCount = modesel_GameTotal = modesel_GameUnlockCount = 0;
    for (i = 0; i < 72; i++) {
        if (mgInfoTbl[i].ovlNo == 0 || i == MG_RAINBOW_RUN || i == MG_DUNGEON_DASH) {
            continue;
        }
        type = mgInfoTbl[i].type;
        if (GWMgUnlockCheck(i) != 0) {
            if (GWMgPlayedCheck(i) != 0) {
                modesel_TypeBoughtList[type][modesel_TypeBoughtCount[type]] = i;
                modesel_TypeBoughtCount[type]++;
                modesel_GameBoughtCount++;
            } else {
                modesel_TypeToBuyList[type][modesel_TypeToBuyCount[type]] = i;
                modesel_TypeToBuyCount[type]++;
                modesel_GameToBuyCount++;
            }
            modesel_GameUnlockCount++;
        }
        modesel_GameTotal++;
        modesel_TypeTotal[type]++;
    }
    if (GWMgPlayedCheck(MG_RAINBOW_RUN) != 0) {
        modesel_TypeBoughtList[MG_TYPE_1VS3][modesel_TypeBoughtCount[MG_TYPE_1VS3]] = MG_RAINBOW_RUN;
        modesel_TypeBoughtCount[MG_TYPE_1VS3]++;
        modesel_GameBoughtCount++;
        modesel_GameUnlockCount++;
        modesel_GameTotal++;
        modesel_TypeTotal[MG_TYPE_1VS3]++;
    }
    if (GWMgPlayedCheck(MG_DUNGEON_DASH) != 0) {
        modesel_TypeBoughtList[MG_TYPE_2VS2][modesel_TypeBoughtCount[MG_TYPE_2VS2]] = MG_DUNGEON_DASH;
        modesel_TypeBoughtCount[MG_TYPE_2VS2]++;
        modesel_GameBoughtCount++;
        modesel_GameUnlockCount++;
        modesel_GameTotal++;
        modesel_TypeTotal[MG_TYPE_2VS2]++;
    }
}
