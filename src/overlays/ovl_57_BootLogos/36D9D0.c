/*
 * The logos at the start of the console, three pictures one after the other. START skips them. Then follows the title
 * screen. Mario Party 3 has the same screen (overlay boot).
 */
#include "common.h"
#include "game/save.h"
#include "game/ovlno.h"

extern s32 boot_WarmBootF; // 1 when the logos are skipped
extern s32 boot_StartF; // start was pressed
extern Process *boot_MainProc; // task of the main part

void boot_ExitCheck(omObjData *obj);
void boot_StartCheck(omObjData *obj);
void boot_Main(void);
void boot_Exit(omObjData *obj);

// Creates the tasks of the logos.
void boot_Setup(void) {
    Hu3DCamInit(1);
    omInitObjMan(16, 4);
    omPauseDisableF = 1;
    if (boot_WarmBootF == 0) {
        GWContErrorSet();
        boot_MainProc = omAddPrcObj(boot_Main, 0xA, 0, 0);
        omAddObj(1000, 0, 0, -1, boot_ExitCheck);
    } else {
        boot_MainProc = omAddPrcObj(boot_Main, 0xA, 0, 0);
        omAddObj(1000, 0, 0, -1, boot_ExitCheck);
        omAddObj(10, 0, 0, -1, boot_StartCheck);
    }
}

// Entry at the start of the console.
void boot_OvlEntry1(void) {
    boot_WarmBootF = 0;
    boot_Setup();
}

// Entry when the logos come again.
void boot_OvlEntry2(void) {
    boot_WarmBootF = 1;
    boot_Setup();
}

// Fades out when the logos are over or skipped.
void boot_ExitCheck(omObjData *obj) {
    if (((omSysExitReq != 0) || (boot_StartF != 0)) && (WipeStatGet() == 0)) {
        WipeColorSet(0, 0, 0);
        InitFadeOut(0, 9);
        obj->func = boot_Exit;
        if ((omSysExitReq != 0) && (WipeStatGet() == 0)) {
            WipeColorSet(0, 0, 0);
            InitFadeOut(0, 9);
            obj->func = boot_Exit;
        }
    }
}

// Goes on to the title screen.
void boot_Exit(omObjData *obj) {
    if (WipeStatGet() == 0) {
        if (boot_WarmBootF != 0) {
            omOvlGotoEx(OVL_TITLE, 1,
                        OM_OVLSTAT_LARGE_BUF | OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
            return;
        }
        omOvlCallEx(OVL_TITLE, 1, OM_OVLSTAT_LARGE_BUF | OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
        omOvlHisChg(1, OVL_TITLE, 0, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
    }
}

// START skips the logos.
void boot_StartCheck(omObjData *obj) {
    s32 count;

    if (WipeStatGet() == 0) {
        count = GWContErrorGet();
        if ((count == 1) && (HuGetPadInserted(0) != 0) && (HuPadBtnDown[0] & START_BUTTON)) {
            boot_StartF = count;
        }
    }
}

// Shows the two logos.
void boot_Main(void) {
    s16 anim;
    u16 sprite;

    anim = espFileLoad(0x90000);
    sprite = InitEspriteSlot(anim, 0, 1);
    espPosSet(sprite, 0xA0, 0x78);
    espDispOn(sprite);
    espPriSet(sprite, 0xFFFF);
    InitFadeIn(0, 0x1E);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(45);
    InitFadeOut(0, 9);

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    espKill(sprite);
    SprAnimKill(anim);
    HuPrcSleep(9);
    anim = espFileLoad(0x90001);
    sprite = InitEspriteSlot(anim, 0, 1);
    espPosSet(sprite, 0xA0, 0x78);
    espDispOn(sprite);
    espPriSet(sprite, 0xFFFF);
    InitFadeIn(0, 9);

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(45);
    InitFadeOut(0, 9);

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    espKill(sprite);
    SprAnimKill(anim);
    HuPrcSleep(9);
    sprite = InitEspriteSlot(espFileLoad(0x90002), 0, 1);
    espPosSet(sprite, 0xA0, 0x78);
    espDispOn(sprite);
    espPriSet(sprite, 0xFFFF);
    InitFadeIn(0, 9);

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    HuPrcSleep(45);
    omSysExitReq = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}
