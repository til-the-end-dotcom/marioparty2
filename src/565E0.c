/*
 * Board: message windows. Most functions differ only in who may close the window, its height and the
 * texts inserted.
 *
 * Mario Party 3: src/overlays/ovl_80_shared_board/FFB10.c.
 */
#include "common.h"
#include "game/board.h"

extern s16 mbDlgWinTabSize;
extern s16 mbWinAnyPlayerF;

void sMBDlgWinWait(s16 winId);

// Wait for the window to be dismissed.
void sMBDlgWinWait(s16 winId) {
    if ((GwSystem.current_player_index == 4) || (mbWinAnyPlayerF != 0)) {
        MBWinAnyInputWait(winId);
        return;
    }
    MBWinInputWait(winId, GwSystem.current_player_index);
}

// Wait for the text to finish, leaving the window up.
void sMBDlgWinTextWait(s32 winId, s32 playerNo) {
    if (GwSystem.current_player_index == 4 || mbWinAnyPlayerF != 0) {
        MBPlayerChoiceExec((s16)winId);
    } else {
        MBWinInputTextWait((s16)winId, playerNo);
    }
}

// Make a window of the given size, centered from left to right at height y; with y -1 it is centered on the screen.
s16 MBWinCreate(s16 portrait, s16 *size, s16 y) {
    s32 result;

    if (y == -1) {
        if (portrait == y) {
            result = HuWinPortraitCreate(-1, 0, 0, size[0], size[1], 2);
        } else {
            result = HuWinPortraitCreate(portrait, 0, 0, size[0], size[1], 2);
        }
    } else {
        if (portrait == -1) {
            result = HuWinPortraitCreate(-1, 0xA0 - size[0] / 2, y, size[0], size[1], 0);
        } else {
            result = HuWinPortraitCreate(portrait, 0xA0 - size[0] / 2, y, size[0], size[1], 0);
        }
    }

    if (HuWinPauseF == 0) {
        HuWinAttrChange(result, WIN_ATTR_PAUSE_IGNORE, WIN_ATTR_PAUSE_IGNORE);
    }

    return result;
}

// Open a window sized for a message and show it without waiting.
void MBWinOpen(s32 mesNo) {
    s16 size[2];
    s16 winId;

    HuWinMesMaxSizeGet(1, size, mesNo);
    winId = HuWinPortraitCreate(-1, 0, 0, size[0], size[1], 2);
    mbWinId = winId;

    if (HuWinPauseF == 0) {
        HuWinAttrChange(winId, WIN_ATTR_PAUSE_IGNORE, WIN_ATTR_PAUSE_IGNORE);
    }
    HuWinMesSet(winId, mesNo, -1, -1);
    HuWinPortraitOpen(winId);
}

// Open a window with up to five pieces of text inserted into the message. Each is a string or the
// number of a message.
void MBWinInsertOpen(s32 mesNo, char *str0, u32 str1, u32 str2, u32 str3, u32 str4) {
    s16 size[2];
    s16 winId;

    if (str0 != NULL) {
        HuWinInsertMesSizeSet((u32)str0, 0);
    }
    if (str1 != 0) {
        HuWinInsertMesSizeSet(str1, 1);
    }
    if (str2 != 0) {
        HuWinInsertMesSizeSet(str2, 2);
    }
    if (str3 != 0) {
        HuWinInsertMesSizeSet(str3, 3);
    }
    if (str4 != 0) {
        HuWinInsertMesSizeSet(str4, 4);
    }

    HuWinMesMaxSizeGet(1, size, mesNo);
    winId = HuWinPortraitCreate(-1, 0, 0, size[0], size[1], 2);
    mbWinId = winId;

    if (HuWinPauseF == 0) {
        HuWinAttrChange(winId, WIN_ATTR_PAUSE_IGNORE, WIN_ATTR_PAUSE_IGNORE);
    }
    if (str0 != NULL) {
        HuWinInsertMesSet(winId, (u32)str0, 0);
    }
    if (str1 != 0) {
        HuWinInsertMesSet(winId, str1, 1);
    }
    if (str2 != 0) {
        HuWinInsertMesSet(winId, str2, 2);
    }
    if (str3 != 0) {
        HuWinInsertMesSet(winId, str3, 3);
    }
    if (str4 != 0) {
        HuWinInsertMesSet(winId, str4, 4);
    }
    HuWinMesSet(winId, mesNo, -1, -1);
    HuWinPortraitOpen(winId);
}

// Wait for the current window's text on behalf of a player.
void MBWinTextWait(s32 playerNo) {
    sMBDlgWinTextWait(mbWinId, playerNo);
}

// Close and remove the current window.
void MBWinCloseKill(void) {
    HuWinPortraitClose(mbWinId, 0);
    HuWinKill(mbWinId);
}

// Show a message, wait for it to be dismissed and remove it.
void MBDlgResultWinExec(s32 mesNo) {
    s16 size[2];
    s16 winId;

    HuWinMesMaxSizeGet(1, size, mesNo);
    winId = HuWinPortraitCreate(-1, 0, 0, size[0], size[1], 2);
    mbDlgWinId = winId;

    if (HuWinPauseF == 0) {
        HuWinAttrChange(winId, WIN_ATTR_PAUSE_IGNORE, WIN_ATTR_PAUSE_IGNORE);
    }
    HuWinMesSet(winId, mesNo, -1, -1);
    HuWinPortraitOpen(winId);
    sMBDlgWinWait(winId);
    HuWinPortraitClose(winId, 0);
    HuWinKill(winId);
}

// Show a message at height y, wait for it to be dismissed and remove it.
void MBDlgWinExecY(s16 portrait, s32 mesNo, s32 y) {
    s16 size[2];
    s16 winId;

    HuWinMesMaxSizeGet(1, size, mesNo);
    winId = MBWinCreate(portrait, size, y);
    mbDlgWinId = winId;
    HuWinMesSet(winId, mesNo, -1, -1);
    HuWinPortraitOpen(winId);
    sMBDlgWinWait(winId);
    HuWinPortraitClose(winId, 0);
    HuWinKill(winId);
}

// Show a message at the default height, wait for it to be dismissed and remove it.
void MBDlgWinExec(s32 portrait, s32 mesNo) {
    MBDlgWinExecY(portrait, mesNo, -1);
}

// Shows a message that any player can dismiss, waits and removes it.
void MBDlgWinExecAny(s16 portrait, s32 mesNo) {
    mbWinAnyPlayerF = 1;
    MBDlgWinExecY(portrait, mesNo, -1);
    mbWinAnyPlayerF = 0;
}

// Shows a message at height y that any player can dismiss, waits and removes it.
void MBDlgWinExecYAny(s16 portrait, s32 mesNo, s16 y) {
    mbWinAnyPlayerF = 1;
    MBDlgWinExecY(portrait, mesNo, y);
    mbWinAnyPlayerF = 0;
}

// Open a message window and return at once.
void MBDlgWinCreate(s32 portrait, s32 mesNo) {
    s16 size[2];
    s16 winId;

    HuWinMesMaxSizeGet(1, size, mesNo);
    winId = MBWinCreate(portrait, size, -1);
    mbDlgWinId = winId;
    HuWinMesSet(winId, mesNo, -1, -1);
    HuWinPortraitOpen(winId);
}

// Play the opening animation of the dialog window again.
void MBDlgWinReopen(void) {
    HuWinPortraitOpen(mbDlgWinId);
}

// Close the dialog window with its animation.
void MBDlgWinClose(void) {
    HuWinPortraitClose(mbDlgWinId, 0);
}

// Delete the dialog window.
void MBDlgWinKill(void) {
    HuWinKill(mbDlgWinId);
}

// Opens a message with up to five inserted texts and waits for the text to finish.
void sMBDlgWinInsertCreate(s16 portrait, u32 mess, s32 insert0, s32 insert1, s32 insert2, s32 insert3, s32 insert4, s16 y) {
    s16 size[4];
    s16 winId;

    if (insert0 != 0) {
        HuWinInsertMesSizeSet(insert0, 0);
    }
    if (insert1 != 0) {
        HuWinInsertMesSizeSet(insert1, 1);
    }
    if (insert2 != 0) {
        HuWinInsertMesSizeSet(insert2, 2);
    }
    if (insert3 != 0) {
        HuWinInsertMesSizeSet(insert3, 3);
    }
    if (insert4 != 0) {
        HuWinInsertMesSizeSet(insert4, 4);
    }
    HuWinMesMaxSizeGet(1, size, mess);
    winId = MBWinCreate(portrait, size, y);
    mbDlgWinId = winId;
    if (insert0 != 0) {
        HuWinInsertMesSet(winId, insert0, 0);
    }
    if (insert1 != 0) {
        HuWinInsertMesSet(winId, insert1, 1);
    }
    if (insert2 != 0) {
        HuWinInsertMesSet(winId, insert2, 2);
    }
    if (insert3 != 0) {
        HuWinInsertMesSet(winId, insert3, 3);
    }
    if (insert4 != 0) {
        HuWinInsertMesSet(winId, insert4, 4);
    }
    if (mbDlgWinTabSize != 0) {
        HuWinTabSet(winId, mbDlgWinTabSize);
    }
    HuWinMesSet(winId, mess, -1, -1);
    
    if (portrait == -1) {
        HuWinPortraitOpen(winId);
    } else {
        HuWinPortraitOpen(winId);
    }
    
    sMBDlgWinTextWait(winId, GwSystem.current_player_index);
}

// Open a message with up to five inserted texts at the default height, waiting for the text only.
void MBDlgWinInsertCreate(s16 portrait, u32 mess, s32 insert0, s32 insert1, s32 insert2, s32 insert3, s32 insert4) {
    sMBDlgWinInsertCreate(portrait, mess, insert0, insert1, insert2, insert3, insert4, -1);
}

// Opens a message with up to five inserted texts that any player can dismiss.
void MBDlgWinInsertCreateAny(s16 portrait, s32 mesNo, u32 str0, u32 str1, u32 str2, u32 str3, u32 str4) {
    mbWinAnyPlayerF = 1;
    sMBDlgWinInsertCreate(portrait, mesNo, str0, str1, str2, str3, str4, -1);
    mbWinAnyPlayerF = 0;
}

// Opens a message with inserted texts at height y that any player can dismiss.
void MBDlgWinInsertCreateYAny(s16 portrait, s32 mess, const char *insert0, const char *insert1, const char *insert2, const char *insert3, const char *insert4, s16 y) {
    mbWinAnyPlayerF = 1;
    sMBDlgWinInsertCreate(portrait, mess, (s32)insert0, (s32)insert1, (s32)insert2, (s32)insert3, (s32)insert4, y);
    mbWinAnyPlayerF = 0;
}

// Wait for the current player to answer.
void MBDlgWinPromptWait(void) {
    HuWinData[mbDlgWinId].stat = 1;
    HuPrcVSleep();
    sMBDlgWinTextWait(mbDlgWinId, GwSystem.current_player_index);
}

// Waits until any player answers the window.
void MBDlgWinPromptWaitAny(void) {
    mbWinAnyPlayerF = 1;
    HuWinData[mbDlgWinId].stat = 1;
    HuPrcVSleep();
    sMBDlgWinTextWait(mbDlgWinId, GwSystem.current_player_index);
    mbWinAnyPlayerF = 0;
}

// Set the tab width given to later windows.
void MBDlgWinTabWidthSet(s32 value) {
    mbDlgWinTabSize = value;
}

// Reset the window tab width and the any-player flag. Run at board setup.
void MBDlgWinFlagInit(void) {
    mbDlgWinTabSize = 0;
    mbWinAnyPlayerF = 0;
}
