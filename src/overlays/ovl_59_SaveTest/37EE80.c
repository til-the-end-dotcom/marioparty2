/*
 * A test screen that prints the saved data (EEPROM) as hex numbers. C up and C down turn the pages.
 * Mario Party 3 has a screen of this kind (overlay sldebug).
 */
#include "common.h"
#include "types.h"
#include "engine/debug.h"
#include "game/save.h"

extern u8 eepromTest_DumpBuf[512]; // contents of the save memory
extern s16 eepromTest_DumpOfs; // first byte that is shown
extern RectF eepromTest_ScreenRect; // the whole screen

void eepromTest_QuitCheck(omObjData *);
void eepromTest_Nop(omObjData *obj);
void eepromTest_Main(void);

// Overlay entry of the test screen for the saved data.
void eepromTest_OvlEntry0(void) {
    omInitObjMan(10, 10);
    omSysObjInit();
    Hu3DCamInit(1);
    CameraScissorSet(0, &eepromTest_ScreenRect);
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 120, 120, 120);
    HmfLightColorSet(1, 64, 64, 96);
    HmfLightDirSet(1, -100.0f, 100.0f, 100.0f);
    omAddPrcObj(eepromTest_Main, 0xE000, 0, 0);
    omAddObj(0x4001, 0, 0, -1, eepromTest_Nop);
    omAddObj(0x500, 0, 0, -1, eepromTest_QuitCheck);
    InitFadeIn(0, 0);
}

// Prints a page of the saved data as hex.
void eepromTest_DumpShow(void) {
    s32 offset;
    s32 i, j;

    offset = eepromTest_DumpOfs;
    fontcolor = 15;

    for (i = 0; i < 16 && (i * 8) < ARRAY_COUNT(eepromTest_DumpBuf); i++) {
        sprintf(omDbgStrBuf, "%3X:", offset);
        DrawDebugText(40, (i * 10 + 48), omDbgStrBuf);
        for (j = 0; j < 8; j++) {
            sprintf(omDbgStrBuf, "%02X", eepromTest_DumpBuf[offset + j]);
            DrawDebugText((j * 24 + 80), (i * 10 + 48), omDbgStrBuf);
        }
        offset += 8;
    }
}

// Prints three sizes.
void eepromTest_SizesShow(void) {
    sprintf(omDbgStrBuf, "P:%3X", 0x78);
    DrawDebugText(40, 16, omDbgStrBuf);
    sprintf(omDbgStrBuf, "S:%3X", 0x1C8);
    DrawDebugText(40, 24, omDbgStrBuf);
    sprintf(omDbgStrBuf, "Q:%3X", 0x1F0);
    DrawDebugText(40, 32, omDbgStrBuf);
}

// Turns the pages with the controller.
void eepromTest_Main(void) {
    ReadEepromData(0, eepromTest_DumpBuf, 0x200);
    while (TRUE) {
        HuPrcVSleep();
        if (HuPadBtn[0] & D_CBUTTONS) {
            eepromTest_DumpOfs += 8;
        }
        if (HuPadBtn[0] & U_CBUTTONS) {
            eepromTest_DumpOfs -= 8;
            if (eepromTest_DumpOfs < 0) {
                eepromTest_DumpOfs = 0;
            }
        }
        eepromTest_DumpShow();
        eepromTest_SizesShow();
    }
}

// Leaves the overlay.
void eepromTest_QuitCheck(omObjData *obj) {
    if (omSysExitReq != 0) {
        omOvlReturnEx(1);
    }
}

// Empty function.
void eepromTest_Nop(omObjData *obj) {
}
