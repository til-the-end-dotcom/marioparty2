#ifndef _GAME_WINDOW_H
#define _GAME_WINDOW_H

#include "ultra64.h"

#define WIN_MAX 14 // the first two are the ends of the list
#define WIN_CHOICE_MAX 24
#define WIN_INSERT_MAX 5

// Sprites of a window.
#define WIN_SPR_BG 0
#define WIN_SPR_TEXT 1
#define WIN_SPR_CURSOR 2
#define WIN_SPR_ARROW 3
#define WIN_SPR_IMAGE 4 // to 11, HuWinSprAdd
#define WIN_SPR_ICON 12 // to 21, in the text
#define WIN_SPR_MAX 22

#define MAKE_MESSID(bank, mess) (((bank) << 16)+(mess))
#define MAKE_MESSID_PTR(ptr) ((u32)(ptr))

// Attributes of a window (HuWinAttrChange).
#define WIN_ATTR_NO_CANCEL 0x1
#define WIN_ATTR_COM_KEY 0x2       // the buttons come from the queue of HuWinComKeyAdd
#define WIN_ATTR_OVERWRITE 0x4     // each character erases what is under it
#define WIN_ATTR_HIDDEN 0x8
#define WIN_ATTR_INPUT_LOCK 0x10
#define WIN_ATTR_ALT_SOUND 0x20    // another set of sounds
#define WIN_ATTR_PAUSE_IGNORE 0x40 // goes on while HuWinPauseF is set
#define WIN_ATTR_BOLD 0x80
#define WIN_ATTR_DRAWN 0x100       // a text buffer was drawn to in this frame
#define WIN_ATTR_ANSWERED 0x200    // a button was accepted in this frame
#define WIN_ATTR_STOP 0x400
#define WIN_ATTR_CENTER_X 0x800
#define WIN_ATTR_CENTER_Y 0x1000
#define WIN_ATTR_STYLED 0x2000     // made by HuWinStyledCreate
#define WIN_ATTR_STYLED_OPEN 0x4000
#define WIN_ATTR_CURSOR_STILL 0x8000
#define WIN_ATTR_ALT_DIGITS 0x10000 // digits are taken from the characters 0xA0 to 0xA9
#define WIN_ATTR_OUTLINE 0x20000

// Flags for HuWinCreate.
#define WIN_CREATE_SQUARE 0x1 // corners that are not rounded
#define WIN_CREATE_CENTER 0x2 // in the middle of the screen
#define WIN_CREATE_FREE 0x4 // may reach out of the visible part of the screen
#define WIN_CREATE_NO_BG 0x8

typedef struct HuWinChoice {
    /* 0x00 */ u8 stat;
    /* 0x01 */ char unk01[1];
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 w;
    /* 0x08 */ s16 h;
    /* 0x0A */ char unk0A[6];
} HuWinChoice; // size: 0x10

typedef struct TextWindow {
    /* 0x000 */ u16 palette[16];
    /* 0x020 */ u8 stat;
    /* 0x021 */ u8 padMask;
    /* 0x022 */ s8 color;
    /* 0x023 */ s8 defaultColor;
    /* 0x024 */ u8 bufNo;
    /* 0x025 */ s8 speed;
    /* 0x026 */ s8 charTime;
    /* 0x027 */ u8 charW;
    /* 0x028 */ u8 charH;
    /* 0x029 */ u8 spaceX;
    /* 0x02A */ u8 spaceY;
    /* 0x02B */ char pad2B[1];
    /* 0x02C */ u8 unk_2C;
    /* 0x02D */ u8 bgR;
    /* 0x02E */ u8 bgG;
    /* 0x02F */ u8 bgB;
    /* 0x030 */ s8 choiceNum;
    /* 0x031 */ s8 choiceNo;
    /* 0x032 */ s8 choiceStart;
    /* 0x033 */ u8 outlineColor;
    /* 0x034 */ u8 lastCharW;
    /* 0x035 */ u8 tabWidth;
    /* 0x036 */ char pad36[2];
    /* 0x038 */ u32 attr;
    /* 0x03C */ u16 x;
    /* 0x03E */ u16 y;
    /* 0x040 */ s16 w;
    /* 0x042 */ s16 h;
    /* 0x044 */ s16 bufW;
    /* 0x046 */ s16 bufH;
    /* 0x048 */ u16 centerX;
    /* 0x04A */ u16 centerY;
    /* 0x04C */ s16 textX;
    /* 0x04E */ s16 textY;
    /* 0x050 */ s16 textW;
    /* 0x052 */ s16 textH;
    /* 0x054 */ s16 cursorX;
    /* 0x056 */ s16 cursorY;
    /* 0x058 */ s16 arrowX;
    /* 0x05A */ s16 arrowY;
    /* 0x05C */ s16 timer;
    /* 0x05E */ s16 listPri;
    /* 0x060 */ s16 prio;
    /* 0x062 */ s16 prev;
    /* 0x064 */ s16 next;
    /* 0x066 */ s16 bgSprRes;
    /* 0x068 */ s16 textSprRes;
    /* 0x06A */ s16 cursorSprRes;
    /* 0x06C */ s16 sprGrp;
    /* 0x06E */ s16 sprSlots[WIN_SPR_MAX]; // pictures of the sprites in sprGrp, -1 for none
    /* 0x09A */ s16 cursorStat;
    /* 0x09C */ s16 cursorFromX; // of the move to another choice
    /* 0x09E */ s16 cursorFromY;
    /* 0x0A0 */ s16 cursorToX;
    /* 0x0A2 */ s16 cursorToY;
    /* 0x0A4 */ s16 cursorTimer;
    /* 0x0A6 */ s16 advanceBtn;
    /* 0x0A8 */ s16 btn;
    /* 0x0AA */ s16 sfxId;
    /* 0x0AC */ s8 insertNo;
    /* 0x0AD */ s8 insertFreeF[WIN_INSERT_MAX];
    /* 0x0B2 */ s8 insertColors[WIN_INSERT_MAX + 1]; // the last one is the color of the text around it
    /* 0x0B8 */ void *insertMes[WIN_INSERT_MAX];
    /* 0x0CC */ u8 *mesPtr;
    /* 0x0D0 */ u8 *mesBuf;
    /* 0x0D4 */ u8 mesFreeF;
    /* 0x0D5 */ char padD5[3];
    /* 0x0D8 */ u8 *mesReturnPtr;
    /* 0x0DC */ u8 *bgPixels;
    /* 0x0E0 */ void *textPixels[3];
    /* 0x0EC */ f32 scaleX;
    /* 0x0F0 */ f32 scaleY;
    /* 0x0F4 */ HuWinChoice choices[WIN_CHOICE_MAX];
    /* 0x274 */ s16 imageSlot;
    /* 0x276 */ s16 imageSlot2;
    /* 0x278 */ char pad278[4];
} TextWindow; // size: 0x27C

extern TextWindow* HuWinData;

// src/84FF0.c
void SprDisp(Gfx **gdl, HuSprite *sprite, s32 unused);
void PRENMICallbackVibrator(void);
s32 _InitVibrator(void);
void InitVibrator(void);
s32 _ResetVibrator(s16 *contId);
void ResetVibrator(s16 contId);
void RepeatVibrator(s16 contId, s16 onTime, s16 offTime, s16 duration);
void HuWinInit(void);
s16 HuWinCreate(s16 x, s16 y, s16 w, s16 h, s32 unused, s16 flags);
void HuWinMesSet(s16 win, s32 mess, s16 x, s16 y);
s16 HuWinStrLen(u8 *str);
void HuWinAttrChange(s16 id, s32 mask, s32 flags);
s32 HuWinAttrGet(s16 winId);
void HuWinInsertMesSet(s16 win_id, u32 mess, s8 slot);
s16 HuWinSprAdd(s16 win_id, u32 spriteMainFsPair, s16 x, s16 y, s16 bank);
void HuWinSprKill(s16 winId, s16 slot);
TextWindow *HuWinGet(s16 winId);
s16 HuWinSprIdGet(s16 winId, s16 slot);
void HuWinPosSet(s16 winId, s16 x, s16 y);
void HuWinScaleSet(s16 winId, f32 x, f32 y);
void HuWinCenterPointSet(s16 id, s16 x, s16 y);
void HuWinZRotSet(s16 winId, f32 degrees);
void HuWinMesSpeedSet(s16 winId, s32 speed);
void HuWinPriSet(s16 winId, s32 priority);
void HuWinBGTPLvlSet(s16 winId, s16 alpha);
void HuWinMesTPLvlSet(s16 win_id, s32 alpha);
void HuWinMesColSet(s16 winId, s32 color);
void HuWinMesPalSet(s16 id, u8 idx, u8 r, u8 g, u8 b);
void HuWinMesPalFirstSet(s16 winId, s32 r, s32 g, s32 b);
void HuWinMesClear(s16 winId);
void HuWinSizeIgnoreBreaks(void);
void HuWinProc(void);
s16 HuWinStatGet(s16 id);
void HuWinTabSet(s16 winId, s16 width);
s32 HuWinChoiceWait(s16 id, s16 initial, s32 noCancel);
void HuWinKill(s16 win);
void HuWinAllKill(void);
void HuWinComKeyWait(s16 pad0, s16 pad1, s16 pad2, s16 pad3, u8 delay);
void HuWinComKeyGet(s16 pad0, s16 pad1, s16 pad2, s16 pad3);
void HuWinComKeyReset(void);
void HuWinStrConvert(void *dst, const void *str);
void HuWinBGColSet(s16 win, u8 r, u8 g, u8 b);
void HuWinPadMaskSet(s16 winId, s16 padMask);
void HuWinDispOff(s16 id);
void HuWinDispOn(s16 id);
void HuWinInputLockSet(s16 winId, s32 lock);
void HuWinChoiceDisable(s32 winId, s16 choice);
void HuWinStub(s16 winId);
s16 HuWinChoiceNoGet(s32 winId);
void HuWinInsertMesSetStrip(s16 winId, u32 mess, s8 slot);
void HuWinInsertMesSizeSet(u32 mess, s16 index);
void HuWinInsertMesSizeSetStrip(u8 *mess, s16 slot);
void HuWinInsertMesColSet(s16 winId, s16 slot, s8 color);
void HuWinSizeTabSet(s8 width);
void HuWinMesMaxSizeGet(s16 count, s16 *out, ...);
void HuWinMesRangeSizeGet(s16 *out, s16 first, s16 last);
void HuWinAdvanceButtonSet(s32 winId, s16 buttons);
s32 HuWinStyledCreate(s32 x, s32 y, s32 type);
void HuWinStyledOpen(s32 winId, s32 playSe);
void HuWinStyledDispOn(s32 winId);
void HuWinStyledClose(s32 winId, s32 playSe);
void HuWinStyledTPLvlSet(s32 win, s32 alpha);
void HuWinStyledKill(s16 winId);
void HuWinStyledPriSet(s16 winId, s32 priority);
s32 HuWinPortraitCreate(s16 portrait, s32 x, s32 y, s32 width, s32 height, u16 flags);
void HuWinPortraitOpen(s16 win);
void HuWinPortraitChange(s16 win, s16 picture);
void HuWinPortraitClose(s16 winId, s16 instant);

extern Gfx *HuSprDispListBuf;
extern u8 HuWinSizeBreakIgnoreF;
extern Vtx *HuSprVtxBufPtr;

#endif
