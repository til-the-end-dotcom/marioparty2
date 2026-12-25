/*
 * The title screen and the opening scene: the story how the new world got its name and how Bowser attacked it, told as
 * a play on a stage.
 *
 * opening_SceneExec and opening_TitleExec run as tasks; opening_SceneMain and opening_TitleMain hold the states around
 * them (fade in, wait for START, fade out, next overlay). The rest are tools for the scene: fade, spotlight, sprites,
 * walking and turning figures, faces, motions and single effects. The parts of the scene come in pairs, ...Start
 * creates an object and ...Main moves it. Mario Party 3 has the same overlay (opening).
 */
#include "common.h"
#include "types.h"
#include "game/board.h"
#include "engine/debug.h"
#include "game/careffect.h"
#include "game/effect.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/ovlno.h"

#define SPRITE_COUNT 16

// the figures, index of opening_Actors and opening_ActorTbl. The first six have the numbers of the characters.
enum {
    ACTOR_MARIO,
    ACTOR_LUIGI,
    ACTOR_PEACH,
    ACTOR_YOSHI,
    ACTOR_WARIO,
    ACTOR_DONKEY,
    ACTOR_TOAD, // tells the story
    ACTOR_KOOPA,
    ACTOR_BOWSER
};

#define CLAMP_ALPHA(alpha) (((alpha) < 50) ? 50 : (((alpha) > 255) ? 255 : (alpha)))

/* an 8 bit image that is drawn into the shared canvas */
typedef struct CanvasLayer {
    /* 0x00 */ u8 r; // only the color of the first layer is used, for the whole canvas
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
    /* 0x04 */ s32 x;
    /* 0x08 */ s32 y;
    /* 0x0C */ s32 width;
    /* 0x10 */ s32 height;
    /* 0x14 */ u8 *data;
} CanvasLayer; // sizeof 0x18

typedef struct CanvasImage {
    /* 0x00 */ s32 width;
    /* 0x04 */ s32 height;
    /* 0x08 */ u8 *data;
} CanvasImage;

typedef struct OpeningSprite {
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 anim;
    /* 0x08 */ s32 group;
    /* 0x0C */ char unk0C[0x10];
} OpeningSprite; // sizeof 0x1C

/* omObjData of a puff of fire: trans is its place, rot the speed, scale the time and the size, work the numbers */
typedef struct OpeningPuff {
    /* 0x00 */ char unk00[0x18];
    /* 0x18 */ Vec pos;
    /* 0x24 */ Vec speed;
    /* 0x30 */ f32 time;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 scale;
    /* 0x3C */ char unk3C[0x10];
    /* 0x4C */ u8 model[2];
    /* 0x4E */ u8 effect[2];
} OpeningPuff;

/* moves the object name0 of a model to the place of the object name1 in another model */
typedef struct VtxBlendWork {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 other;
    /* 0x04 */ const char *name0;
    /* 0x08 */ const char *name1;
    /* 0x0C */ f32 ratio;
} VtxBlendWork; // sizeof 0x10

typedef struct OpeningModels {
    /* 0x00 */ s16 stage; // the stage
    /* 0x02 */ s16 lift; // brings Bowser up through the floor
    /* 0x04 */ s16 sideCurtains; // they move to their places in the next two
    /* 0x06 */ s16 sideCurtainsOpenB; // open, after the change of the scene
    /* 0x08 */ s16 sideCurtainsOpenA; // open, before the change of the scene
    /* 0x0A */ s16 curtain; // it moves to its place in the next one
    /* 0x0C */ s16 curtainOpen;
    /* 0x0E */ s16 hanger; // Wario comes down on it
    /* 0x10 */ s16 rope; // Peach pulls it
    /* 0x12 */ s16 marioSign; // "Mario Land", brought by the two carriers
    /* 0x14 */ s16 warioSign; // "Wario Land", brought by the two carriers
    /* 0x16 */ s16 peachSign; // comes down when Peach pulls the rope
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 shine; // light out of the floor when Bowser comes
    /* 0x1C */ s16 carrierRight;
    /* 0x1E */ s16 carrierLeft;
    /* 0x20 */ char unk20[0x20];
} OpeningModels; // sizeof 0x40

typedef struct OpeningMotion {
    /* 0x00 */ s32 file;
    /* 0x04 */ s32 handle;
    /* 0x08 */ const char *name;
} OpeningMotion; // sizeof 0xC

typedef struct CharModelInfo {
    /* 0x00 */ s32 file;
    /* 0x04 */ s32 flags;
    /* 0x08 */ f32 rot;
    /* 0x0C */ f32 scale;
    /* 0x10 */ f32 shadowScale;
    /* 0x14 */ OpeningMotion *motions;
} CharModelInfo; // sizeof 0x18

typedef struct StageModelInfo {
    /* 0x00 */ s32 file;
    /* 0x04 */ Vec pos;
    /* 0x10 */ f32 rot;
    /* 0x14 */ f32 scale;
} StageModelInfo; // sizeof 0x18

typedef struct MotionSet {
    /* 0x00 */ s32 character;
    /* 0x04 */ s32 count;
} MotionSet;

typedef struct {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ f32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
} WalkWork;

typedef struct ColorRGBA {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
} ColorRGBA;

extern s32 opening_SceneState; // state of the scene, 5 at the end
extern u16 opening_NextEvent; // its event
extern s32 opening_NextOvl; // overlay that comes next
extern u16 opening_NextStat; // its status
extern u8 *opening_SpotBuf; // pictures of the light, one for each frame
extern u16 opening_FadeModel; // model that draws the fade
extern WalkWork opening_WalkTask; // object that is moved
extern s32 opening_TitleStartF; // the title was reached
extern Process *opening_SceneProcObj; // task of the scene
extern omObjData *opening_SceneObj; // object of the scene
extern s32 opening_MesWin; // window of the messages
extern ColorRGBA opening_FadeColor; // color of the fade
extern Gfx opening_FadeGfx[]; // drawing list before the fade
extern s32 opening_MesWinRect[]; // place and size of the message window
extern Gfx opening_SpotGfx[]; // drawing list before the spotlight
extern ColorRGBA *opening_WipePicWork; // cover over the logo of the title, a hole opens in it
extern Vec opening_DebugCameraPos; // what is added to the place of the camera
extern s32 opening_BowserFaceB; // face of Bowser
extern CharModelInfo opening_ActorTbl[]; // model and motions of each figure
extern StageModelInfo opening_StageTbl[]; // models of the stage
extern Vec opening_CameraPos; // position of the camera
extern Vec opening_CameraAt; // what the camera looks at
extern Vec opening_CameraUp; // where up is
extern MotionSet opening_MotionNumTbl[]; // number of motions of each figure
extern s32 opening_SpotWidth; // width of the picture of the light
extern s32 opening_SpotHeight; // height of the picture of the light
extern s16 opening_SpotHook; // hook that draws the light
extern s32 opening_WipePicWidth; // width of the picture
extern s32 opening_WipePicHeight; // height of the picture
extern s16 opening_WipePicHook; // hook that draws the picture
extern Process *opening_CameraTask; // task of the camera
extern Object *opening_Actors[]; // the figures
extern OpeningModels opening_StageModels; // models of the stage
extern OpeningSprite opening_Sprites[]; // sprites of the scene
extern s16 opening_MusicNo; // the music that plays
extern VtxBlendWork opening_CurtainBlend; // movement of the curtain
extern VtxBlendWork opening_SideCurtainBlendR; // movement of the right side curtain
extern VtxBlendWork opening_SideCurtainBlendL; // movement of the left side curtain
extern Vec opening_PeachSignPos; // place of the sign of Peach
extern CanvasLayer opening_SpotLayers[]; // spots of light
extern u8 *opening_WipePicMask; // shape of the hole
extern CanvasImage opening_SpotImage; // picture of one spot of light
extern u8 *opening_SpotBufNow; // picture of the light of this frame
extern s32 opening_MarioFaceA; // face of Mario
extern s32 opening_MarioFaceB; // face of Mario
extern s32 opening_MarioFaceC; // face of Mario
extern s32 opening_MarioFaceD; // face of Mario
extern s32 opening_LuigiFace; // face of Luigi
extern s32 opening_PeachFaceA; // face of Peach
extern s32 opening_PeachFaceB; // face of Peach
extern s32 opening_PeachFaceC; // face of Peach
extern s32 opening_PeachFaceD; // face of Peach
extern s32 opening_YoshiFaceA; // face of Yoshi
extern s32 opening_YoshiFaceB; // face of Yoshi
extern s32 opening_ToadFace; // face of Toad
extern s32 opening_KoopaFaceA; // face of the Koopa Troopa
extern s32 opening_KoopaFaceB; // face of the Koopa Troopa
extern s32 opening_BowserFaceA; // face of Bowser
extern s32 opening_LuigiFaceTbl[]; // faces of Luigi
extern s32 opening_WarioFaceTbl[]; // faces of Wario
extern Gfx opening_WipePicGfx[]; // drawing list before this picture

void opening_TitleCreate(void);
void opening_NextOvlSet(s32 overlay, u16 event, u16 stat);
void opening_MesClose(void);
s32 opening_FrameNoGet(void);
void opening_WalkClear(void);
void opening_WalkEnd(void);
void opening_TitleStartClear(void);
void opening_CameraSet(void);
void opening_CameraProc(void);
void opening_WarioSignFallProc(void);
void opening_PeachSignRiseProc(void);
Process *opening_SceneProcCreate(void);
omObjData *opening_SceneObjCreate(void);
omObjData *opening_TitleObjCreate(void);
Process *opening_TitleProcCreate(void);
void opening_SpotInit(void);
void opening_SpotFollowMain(omObjData *obj);
void opening_FadeInit(void);
void opening_RopeLeaveMain(omObjData *obj);
void opening_SceneMain(omObjData *obj);
void opening_TitleMain(omObjData *obj);
void opening_SceneObjInit(omObjData *obj);
void opening_TitleObjInit(omObjData *obj);
void opening_SceneProc(void);
void opening_TitleProc(void);
void opening_WipePicDraw(Gfx **dl, s32 unused1, s32 unused2);
void opening_End(void);
void opening_Close(omObjData *obj);
s32 opening_CheckStart(void);
void opening_NextOvlGoto(void);
void opening_NextOvlCall(void);
s16 opening_FadeHookCreate(void);
void opening_SpotColorSet(u8 r, u8 g, u8 b, u8 a);
void opening_SpotCanvasClear(u8 color);
void opening_SpotCanvasPaste(CanvasLayer *layer, s32 x, s32 y);
s16 opening_SpotHookCreate(void);
void opening_SpriteAlphaCopy(s16 dstGroup, s16 dstMember, s16 srcGroup, s16 srcMember);
void opening_WipePicFree(void);
void opening_TitleExec(void);
void opening_TitlePicInit(void);
void opening_TitlePicOpen(void);
omObjData *opening_PuffCreate(s16 effect, f32 x, f32 y, f32 z, f32 scale);
void opening_PuffMain(omObjData *obj);
s32 opening_MusicPlay(s32 musicId);
s32 opening_FXPlay(s32 seId);
s32 opening_TitleStartGet(void);
Process *opening_CameraCreate(void);
void opening_CameraNop(void);
void opening_FaceSet2(s16 model, s16 index, s32 value);
void opening_SceneCreate(void);
void opening_SceneExec(void);
void opening_MotionInit(void);
void opening_MotionLoad(s32 character, s32 index);
Object *opening_ObjCreate(s32 file, s32 flags, f32 scale, f32 shadowScale, s32 *motions);
void opening_FaceCharSet(s16 model, s16 character, s16 index);
void opening_FaceSet1(s16 model, s16 index, s32 value);
void opening_SpotFollow(Vec *pos, s32 frames);
void opening_CurtainOpen(s32 frames);
void opening_SpotFadeIn(u16 alpha, s32 frames);
void opening_MesTimerMotion(s32 mes, s32 frames);
omObjData *opening_MarioSignStart(void);
void opening_SpotFadeOut(u16 alpha, s32 frames);
void opening_MotionShiftSet(s32 character, s32 index, s16 frame, s16 time, s16 attr);
omObjData *opening_HangerCreate(void);
omObjData *opening_SpotFollowCreate(void);
void opening_MarioSignExplodeStart(void);
omObjData *opening_HangerLeave(f32 x, f32 y, f32 z);
void opening_SpotFollowFadeIn(Vec *pos, u16 alpha, s32 frames);
void opening_MotionKill(s32 character, s32 index);
omObjData *opening_WarioSignStart(void);
void opening_WarioSignFallStart(void);
s32 opening_MotionGet(s32 character, s32 index);
omObjData *opening_PeachSignStart(void);
omObjData *opening_RopeLeaveStart(void);
Process *opening_PeachSignRiseStart(void);
void opening_SideCurtainClose(s32 frames);
void opening_SpotFollowFadeOut(Vec *pos, u16 alpha, s32 frames);
omObjData *opening_MesTimer(s32 mes, s32 frames);
void opening_FaceAnimKill1(s32 index);
void opening_SideCurtainOpen(s32 frames);
omObjData *opening_BowserFireStart(void);
void opening_FaceAnimKill2(s32 index);
void opening_MotionSet(s32 character, s32 index, s16 attr);
void opening_CurtainClose(s32 frames);

// Does nothing and returns 0.
s32 opening_CopyProtectCheck(s32 unused) {
    return 0;
}

// Creates the tasks of the opening scene.
void opening_SceneCreate(void) {
    opening_SceneProcObj = opening_SceneProcCreate();
    opening_SceneObj = opening_SceneObjCreate();
}

// Creates the tasks of the title screen.
void opening_TitleCreate(void) {
    opening_SceneObj = opening_TitleObjCreate();
    opening_SceneProcObj = opening_TitleProcCreate();
}

// Creates the object that runs the opening scene.
omObjData *opening_SceneObjCreate(void) {
    omObjData *obj = omAddObj(0x1001, 16, 0, -1, opening_SceneObjInit);

    opening_SceneObjInit(obj);
    return obj;
}

// Prepares that object.
void opening_SceneObjInit(omObjData *obj) {
    opening_NextOvlSet(OVL_TITLE, 0, 0x192);
    opening_SceneState = 0;
    obj->func = opening_SceneMain;
}

// Creates the object that runs the title screen.
omObjData *opening_TitleObjCreate(void) {
    omObjData *obj = omAddObj(0x1000, 16, 0, -1, opening_TitleObjInit);

    opening_TitleObjInit(obj);
    return obj;
}

// Prepares that object.
void opening_TitleObjInit(omObjData *obj) {
    opening_NextOvlSet(OVL_TITLE, 1, 0x192);
    opening_SceneState = 0;
    obj->func = opening_TitleMain;
}

// Ends the scene when the overlay has to end.
void opening_ExitRequestCheck(void) {
    if (opening_SceneState < 5) {
        if (opening_SceneState >= 3 && omSysExitReq == 1) {
            opening_End();
        }
    }
}

// Ends the scene.
void opening_End(void) {
    if (opening_SceneState < 5) {
        if (opening_SceneState >= 3) {
            opening_SceneState = 5;
        }
    }
}

// Sets the state unless the scene is ending.
void opening_StateSet(s32 state) {
    if (opening_SceneState < 5) {
        if (opening_SceneState >= 3) {
            opening_SceneState = state;
        }
    }
}

// States of the opening scene.
void opening_SceneMain(omObjData *obj) {
    opening_ExitRequestCheck();
    switch (opening_SceneState) {
        case 0:
            opening_SceneState = 1;
            break;
        case 1:
            InitFadeIn(0, 16);
            opening_SceneState = 2;
            break;
        case 2:
            if (WipeStatGet() == 0) {
                opening_SceneState = 3;
            }
            break;
        case 3:
            if (opening_CheckStart() != 0) {
                opening_SceneState = 5;
            }
            break;
        case 5:
            InitFadeOut(0, 20);
            HuAudSeqFadeOut(20);
            opening_SceneState = 6;
            break;
        case 6:
            if (WipeStatGet() == 0) {
                opening_SceneState = 7;
            }
            break;
        case 7:
            opening_Close(obj);
            opening_NextOvlGoto();
            break;
        case 4:
            if (opening_CheckStart() != 0) {
                opening_SceneState = 8;
            }
            break;
        case 8:
            InitFadeOut(0, 20);
            HuAudSeqFadeOut(20);
            opening_SceneState = 9;
            break;
        case 9:
            if (WipeStatGet() == 0) {
                opening_SceneState = 10;
            }
            break;
        case 10:
            opening_Close(obj);
            opening_NextOvlSet(OVL_MODE_SELECT, 0, 0x1081);
            opening_NextOvlCall();
            omOvlHisChg(1, OVL_TITLE, 0, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
            break;
    }
}

// States of the title screen.
void opening_TitleMain(omObjData *obj) {
    opening_ExitRequestCheck();
    switch (opening_SceneState) {
        case 0:
            opening_SceneState = 1;
            opening_TitleStartClear();
            break;
        case 1:
            InitFadeIn(0, 16);
            opening_SceneState = 2;
            break;
        case 2:
            if (WipeStatGet() == 0) {
                opening_SceneState = 3;
            }
            break;
        case 3:
            if (opening_CheckStart() != 0 && opening_TitleStartGet() != 0) {
                opening_SceneState = 8;
            }
            break;
        case 5:
            InitFadeOut(0, 20);
            HuAudSeqFadeOut(20);
            opening_SceneState = 6;
            break;
        case 6:
            if (WipeStatGet() == 0) {
                opening_SceneState = 7;
            }
            break;
        case 7:
            opening_Close(obj);
            opening_NextOvlSet(OVL_BOOT_LOGOS, 1, 0x92);
            opening_NextOvlGoto();
            break;
        case 8:
            InitFadeOut(0, 20);
            HuAudSeqFadeOut(20);
            opening_SceneState = 9;
            break;
        case 9:
            if (WipeStatGet() == 0) {
                opening_SceneState = 10;
            }
            break;
        case 10:
            opening_Close(obj);
            opening_NextOvlSet(OVL_MODE_SELECT, 0, 0x1081);
            opening_NextOvlCall();
            omOvlHisChg(1, OVL_TITLE, 0, OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3 | OM_OVLSTAT_REVERB_1);
            break;
    }
}

// Frees everything.
void opening_Close(omObjData *obj) {
    s32 i;

    opening_CameraNop();
    opening_WipePicFree();
    MBBackKill();
    MBBackClose();
    MBDiceKillAll();
    MBMotionEndShiftClose();
    for (i = 0; i < 4; i++) {
        MBPlayerModelKill(i);
    }
    HuWinAllKill();
    HuAudFXStopAll();
}

// Has START been pressed.
s32 opening_CheckStart(void) {
    if (GWContErrorGet() == 0) {
        return FALSE;
    }
    if (HuGetPadInserted(0) && (HuPadBtnDown[0] & START_BUTTON)) {
        return TRUE;
    }
    return FALSE;
}

// Is there a controller.
s32 opening_PadIsInserted(void) {
    return GWContErrorGet() != 0;
}

// State of the scene.
s32 opening_StateGet(void) {
    return opening_SceneState;
}

// Keeps the overlay to go to.
void opening_NextOvlSet(s32 overlay, u16 event, u16 stat) {
    opening_NextOvl = overlay;
    opening_NextEvent = event;
    opening_NextStat = stat;
}

// Goes to that overlay.
void opening_NextOvlGoto(void) {
    omOvlGotoEx(opening_NextOvl, opening_NextEvent, opening_NextStat);
}

// Calls that overlay.
void opening_NextOvlCall(void) {
    omOvlCallEx(opening_NextOvl, opening_NextEvent, opening_NextStat);
}

// Prepares window, fade and canvas.
void opening_CanvasInit(void) {
    opening_FadeInit();
    opening_SpotInit();
    opening_MesWin = -1;
}

// Frees the canvas memory.
void opening_CanvasFree(void) {
    if (opening_SpotBuf != NULL) {
        HuMemFree(opening_SpotBuf);
    }
}

// Creates the window for the talk.
s32 opening_WinCreate(s32 x, s32 y, s32 columns, s32 rows) {
    s16 win = HuWinCreate(x, y, columns * 10 + 16, rows * 14 + 6, 0, WIN_CREATE_NO_BG);
    s32 window = win;

    HuWinMesSpeedSet(window, 0);
    HuWinBGTPLvlSet(window, 0);
    HuWinStub(win);
    return win;
}

// Shows a message and waits some frames.
void opening_MesShow(s32 mes, s32 wait) {
    if (opening_MesWin == -1) {
        TextWindow *window;

        opening_MesWin = opening_WinCreate(opening_MesWinRect[0], opening_MesWinRect[1], opening_MesWinRect[2], opening_MesWinRect[3]);
        HuWinMesPalSet(opening_MesWin, 2, 0xFF, 0, 0);
        HuWinMesPalSet(opening_MesWin, 4, 0, 0x90, 0);
        HuWinMesPalSet(opening_MesWin, 5, 0, 0xB0, 0xC0);
        HuWinMesPalSet(opening_MesWin, 6, 0xFF, 0xAD, 0);
        HuWinMesPalFirstSet(opening_MesWin, 0xC0, 0xC0, 0xC0);
        HuWinBGColSet(opening_MesWin, 0xF0, 0xF0, 0xE0);
        HuWinBGTPLvlSet(opening_MesWin, 0xFF);
        HuWinMesColSet(opening_MesWin, 1);
        window = &HuWinData[opening_MesWin];
        SprPrioSet(window->sprGrp, HuWinSprAdd(opening_MesWin, 0xE0015, 0x83, 0x10, 0), 15000);
    }
    HuWinMesClear(opening_MesWin);
    HuWinMesPalFirstSet(opening_MesWin, 0xC0, 0xC0, 0xC0);
    HuWinBGColSet(opening_MesWin, 0xF0, 0xF0, 0xE0);
    HuWinMesColSet(opening_MesWin, 1);
    HuWinBGTPLvlSet(opening_MesWin, 0xFF);
    HuWinMesSet(opening_MesWin, mes, -1, -1);
    HuWinDispOn(opening_MesWin);
    if (wait == -1) {
        while (HuWinStatGet(opening_MesWin)) {
            HuPrcVSleep();
        }
    } else if (wait > 0) {
        HuPrcSleep(wait);
    }
}

// Shows a message, may keep it open.
void opening_MesExec(s32 mes, s32 wait, s32 keepOpen) {
    if (keepOpen) {
        opening_MesShow(mes, wait);
    } else {
        opening_MesShow(mes, 0);
        if (wait == 0) {
            while (HuWinStatGet(opening_MesWin)) {
                HuPrcVSleep();
            }
        } else {
            HuPrcSleep(wait);
        }
        HuWinDispOff(opening_MesWin);
    }
}

// Closes the message.
void opening_MesClose(void) {
    HuWinDispOff(opening_MesWin);
}

// Clears the fade.
void opening_FadeInit(void) {
    opening_FadeModel = 0;
}

// Sets the color of the fade.
void opening_FadeColorSet(u8 r, u8 g, u8 b, u8 a) {
    opening_FadeColor.r = r;
    opening_FadeColor.g = g;
    opening_FadeColor.b = b;
    opening_FadeColor.a = a;
}

// Step of the fade in.
void opening_FadeInMain(omObjData *obj) {
    f32 time = obj->rot.x;
    f32 ratio = time / obj->rot.y;

    if (ratio < 0.0f) {
        ratio = 0.0f;
    }
    opening_FadeColorSet(0, 0, 0, ratio * 255.0f);
    time -= 1.0f;
    if (time < 0.0f) {
        time = 0.0f;
    }
    obj->rot.x = time;
}

// Starts to fade in.
omObjData *opening_FadeInCreate(s32 frames) {
    s16 model = opening_FadeHookCreate();
    omObjData *obj;

    opening_FadeColorSet(0, 0, 0, 255);
    obj = omAddObj(0x1000, 0, 0, -1, opening_FadeInMain);
    omSetRot(obj, frames, frames, 0.0f);
    opening_FadeModel = model;
    return obj;
}

// Step of the fade out.
void opening_FadeOutMain(omObjData *obj) {
    f32 time = obj->rot.x;
    f32 limit = obj->rot.y;
    f32 ratio = time / limit;

    if (ratio > limit) {
        ratio = limit;
    }
    opening_FadeColorSet(0, 0, 0, ratio * 255.0f);
    time += 1.0f;
    if (time > limit) {
        time = limit;
    }
    obj->rot.x = time;
}

// Starts to fade out.
omObjData *opening_FadeOutCreate(s32 frames) {
    s16 model = opening_FadeHookCreate();
    omObjData *obj;

    opening_FadeColorSet(0, 0, 0, 255);
    obj = omAddObj(0x1000, 0, 0, -1, opening_FadeOutMain);
    omSetRot(obj, 0.0f, frames, 0.0f);
    opening_FadeModel = model;
    return obj;
}

// Draws the fade.
void opening_FadeDraw(Gfx **dl, s32 unused1, s32 unused2) {
    gSPDisplayList((*dl)++, opening_FadeGfx);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombineMode((*dl)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetPrimColor((*dl)++, 0, 0, opening_FadeColor.r, opening_FadeColor.g, opening_FadeColor.b, opening_FadeColor.a);
    gDPFillRectangle((*dl)++, 0, 0, 320, 240);
}

// Creates the model that draws the fade.
s16 opening_FadeHookCreate(void) {
    return Hu3DHookFuncCreate(0, opening_FadeDraw, 2);
}

// Number of the display list in use.
s32 opening_FrameNoGet(void) {
    return Hu3DBufNo;
}

// Loads the round mask of the spotlight.
void opening_SpotInit(void) {
    u8 *data;
    u8 *bitmap;
    s32 size;
    s32 i;

    data = DataRead(0xE000F);
    bitmap = data + (data[2] << 8) + data[3];
    opening_SpotImage.width = (bitmap[4] << 8) + bitmap[5];
    opening_SpotImage.height = (bitmap[6] << 8) + bitmap[7];
    bitmap = data + (bitmap[2] << 8) + bitmap[3];
    size = opening_SpotImage.width * opening_SpotImage.height;
    opening_SpotImage.data = HuMemAllocTag(size, OM_OBJ_TAG);
    bcopy(bitmap, opening_SpotImage.data, size);
    DataClose(data);
    opening_SpotWidth = 160;
    opening_SpotHeight = 128;
    opening_SpotBuf = HuMemAllocTag(0xF000, OM_OBJ_TAG);
    opening_SpotBufNow = opening_SpotBuf;
    opening_SpotCanvasClear(0xFF);
    for (i = 0; i < 8; i++) {
        opening_SpotLayers[i].x = opening_SpotLayers[i].y = 0;
        opening_SpotLayers[i].data = NULL;
    }
    opening_SpotColorSet(0, 0, 0, 0x60);
    opening_SpotHook = opening_SpotHookCreate();
}

// Frees it.
void opening_SpotFree(void) {
    s32 i;

    Hu3DModelKill(opening_SpotHook);
    for (i = 0; i < 8; i++) {
        opening_SpotLayers[i].data = NULL;
    }
    HuMemDelayedFree(opening_SpotImage.data);
    HuMemDelayedFree(opening_SpotBuf);
    opening_SpotBuf = NULL;
}

// Sets the color outside of the spotlight.
void opening_SpotColorSet(u8 r, u8 g, u8 b, u8 a) {
    opening_SpotLayers[0].r = r;
    opening_SpotLayers[0].g = g;
    opening_SpotLayers[0].b = b;
    opening_SpotLayers[0].a = a;
}

// Places a mask.
void opening_SpotPosSet(s32 layer, s32 x, s32 y) {
    opening_SpotLayers[layer].x = x;
    opening_SpotLayers[layer].y = y;
}

// Shows a mask at a position.
void opening_SpotShow(s32 layer, s32 x, s32 y, u8 *data) {
    opening_SpotLayers[layer].width = opening_SpotImage.width;
    opening_SpotLayers[layer].height = opening_SpotImage.height;
    opening_SpotLayers[layer].x = x * (1.0 / 1.33f) - 16.0;
    opening_SpotLayers[layer].y = y * (1.0 / 1.33f) - 16.0 - 8.0;
    if (data == NULL) {
        opening_SpotLayers[layer].data = opening_SpotImage.data;
    } else {
        opening_SpotLayers[layer].data = data;
    }
}

// Hides a mask.
void opening_SpotHide(s32 layer) {
    opening_SpotLayers[layer].data = NULL;
}

// Draws all masks.
void opening_SpotDraw(Gfx **dl, s32 unused1, s32 unused2) {
    u8 r = opening_SpotLayers[0].r;
    u8 g = opening_SpotLayers[0].g;
    u8 b = opening_SpotLayers[0].b;
    u8 a = opening_SpotLayers[0].a;
    u8 *buffer;
    u8 *src;
    s32 x;
    s32 y;
    s32 i;

    if (a != 0.0f) {
        opening_SpotBufNow = opening_SpotBuf + opening_SpotHeight * opening_SpotWidth * opening_FrameNoGet();
        buffer = opening_SpotBufNow;
        opening_SpotCanvasClear(0xFF);
        for (i = 0; i < 8; i++) {
            if (opening_SpotLayers[i].data != NULL) {
                opening_SpotCanvasPaste(&opening_SpotLayers[i], opening_SpotLayers[i].x, opening_SpotLayers[i].y);
            }
        }
        gSPDisplayList((*dl)++, opening_SpotGfx);
        gDPSetAlphaCompare((*dl)++, G_AC_THRESHOLD);
        gDPSetBlendColor((*dl)++, 0, 0, 0, 1);
        gDPSetScissor((*dl)++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
        gDPSetTextureFilter((*dl)++, G_TF_BILERP);
        gDPSetRenderMode((*dl)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetCombineLERP((*dl)++, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0);
        gDPSetPrimColor((*dl)++, 0, 0, r, g, b, a);
        for (y = 0; y < opening_SpotHeight; y += 32) {
            for (x = 0; x < opening_SpotWidth; x += 32) {
                src = buffer + (x + y * opening_SpotWidth);
                gDPLoadTextureTile((*dl)++, src, G_IM_FMT_I, G_IM_SIZ_8b, opening_SpotWidth, opening_SpotHeight, 0, 0, 32, 32, 0, 0, 0, 0, 0, 0, 0);
                gSPScisTextureRectangle((*dl)++, x * 8 * 1.33f, y * 8 * 1.33f, (x + 32) * 8 * 1.33f, (y + 32) * 8 * 1.33f, G_TX_RENDERTILE, 0, 0, 0x180, 0x180);
            }
        }
    }
}

// Fills the canvas with a color.
void opening_SpotCanvasClear(u8 color) {
    s32 width = opening_SpotWidth;
    s32 height = opening_SpotHeight;
    u32 *dst = (u32 *) opening_SpotBufNow;
    u32 count = width * height * 0.25;
    u32 i;

    for (i = 0; i < count; i++) {
        *dst++ = (color << 24) | (color << 16) | (color << 8) | color;
    }
}

// Copies a mask into the canvas.
void opening_SpotCanvasPaste(CanvasLayer *layer, s32 x, s32 y) {
    u8 *buffer = opening_SpotBufNow;
    u8 *data = layer->data;
    s32 row;
    s32 col;
    s32 px;
    s32 py;
    u8 color;
    u32 oldColor;

    for (row = 0; row < layer->height; row++) {
        for (col = 0; col < layer->width; col++) {
            px = x + col;
            py = y + row;
            if (px < 0 || px >= opening_SpotWidth) {
                continue;
            }
            if (py < 0 || py >= opening_SpotHeight) {
                continue;
            }
            color = data[col + row * layer->width];
            // pixels outside of the canvas count as white
            if (px < 0 || px >= opening_SpotWidth) {
                oldColor = 255;
            } else if (py < 0 || py >= opening_SpotHeight) {
                oldColor = 255;
            } else {
                oldColor = buffer[px + py * opening_SpotWidth];
            }
            if (oldColor >= color) {
                buffer[px + py * opening_SpotWidth] = color;
            }
        }
    }
}

// Creates the model that draws the masks.
s16 opening_SpotHookCreate(void) {
    return Hu3DHookFuncCreate(0, opening_SpotDraw, 2);
}

// Prepares the movement of an object of a model to its place in another model.
void opening_VtxBlendInit(VtxBlendWork *work, s16 model, const char *name0, s16 other, const char *name1) {
    f32 ratio;

    work->model = model;
    work->other = other;
    work->name0 = name0;
    work->name1 = name1;
    Hu3DModelVtxBufferCopy(model);
    work->ratio = ratio = 0.0f;
    Hu3DModelObjVtxBlendEx(model, other, ratio, name0, name1, 0);
}

// Sets how far the object is: 1 is its own place, 0 the one in the other model.
void opening_VtxBlendSet(VtxBlendWork *work, f32 ratio) {
    work->ratio = ratio;
    Hu3DModelObjVtxBlendEx(work->model, work->other, work->ratio, work->name0, work->name1, 0);
}

// Creates a sprite from a file.
void opening_SpriteCreate(s32 file, s32 x, s32 y, OpeningSprite *sprite) {
    void *data;

    sprite->active = TRUE;
    sprite->group = SprCreate(5, 0);
    data = DataRead(file);
    sprite->anim = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(sprite->group, 0, sprite->anim, 0);
    SprPrioSet(sprite->group, 0, 0x47F4);
    SprAttrSet(sprite->group, 0, HUSPR_ATTR_XLU | HUSPR_ATTR_BACK | HUSPR_ATTR_DISPOFF);
    SprPosSet(sprite->group, 0, x, y);
}

// Shows a sprite.
void opening_SpriteShow(OpeningSprite *sprite) {
    SprAttrReset(sprite->group, 0, HUSPR_ATTR_DISPOFF);
    SprAttrSet(sprite->group, 0, 0);
}

// Hides a sprite.
void opening_SpriteHide(OpeningSprite *sprite) {
    SprAttrReset(sprite->group, 0, 0);
    SprAttrSet(sprite->group, 0, HUSPR_ATTR_DISPOFF);
}

// Sets the priority of a sprite.
void opening_SpritePriSet(OpeningSprite *sprite, s32 prio) {
    SprPrioSet(sprite->group, 0, prio + 0x47F4);
}

// Sets the alpha of a sprite.
void opening_SpriteTPLvlSet(OpeningSprite *sprite, s32 alpha) {
    HuSprAlphaSet(sprite->group, 0, alpha);
}

// Clears all attributes of a sprite.
void opening_SpriteAttrClear(OpeningSprite *sprite) {
    SprAttrReset(sprite->group, 0, 0xFFFF);
}

// Sets attributes of a sprite.
void opening_SpriteAttrSet(OpeningSprite *sprite, s32 attr) {
    SprAttrSet(sprite->group, 0, attr);
}

// Removes a sprite.
void opening_SpriteKill(OpeningSprite *sprite) {
    SprKill(sprite->group);
    SprAnimKill(sprite->anim);
}

// Takes the picture of one sprite as the alpha of another one.
void opening_SpriteMaskSet(OpeningSprite *dst, OpeningSprite *src) {
    opening_SpriteAlphaCopy(dst->group, 0, src->group, 0);
}

// Copies an 8 bit picture into the alpha of a 32 bit picture.
void opening_SpriteAlphaCopy(s16 dstGroup, s16 dstMember, s16 srcGroup, s16 srcMember) {
    HuSprite *dstSprite = HuSprGet(dstGroup, dstMember);
    HuSprite *srcSprite = HuSprGet(srcGroup, srcMember);
    s16 width = dstSprite->res->images->width;
    s16 height = dstSprite->res->images->height;
    ColorRGBA *dst = dstSprite->res->images->pixels;
    u8 *src = srcSprite->res->images->pixels;
    s16 i;

    for (i = 0; i < width * height; i++, src++) {
        dst->a = *src;
        dst++;
    }
}

// Draws the cover.
void opening_WipePicDraw(Gfx **dl, s32 unused1, s32 unused2) {
    s32 left = 28;
    s32 top = 29;
    ColorRGBA *src;
    s32 x;
    s32 y;
    s32 width;
    s32 height;

    gSPDisplayList((*dl)++, opening_WipePicGfx);
    gDPSetScissor((*dl)++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
    gDPSetCombineMode((*dl)++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetRenderMode((*dl)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetPrimColor((*dl)++, 0, 0, 255, 255, 255, 255);
    gDPSetCycleType((*dl)++, G_CYC_1CYCLE);
    gSPSegment((*dl)++, 0, 0);
    for (y = 0; y < opening_WipePicHeight - 16; y += 16) {
        for (x = 0; x < opening_WipePicWidth - 32; x += 32) {
            src = opening_WipePicWork + (x + y * opening_WipePicWidth);
            gDPLoadTextureTile((*dl)++, src, G_IM_FMT_RGBA, G_IM_SIZ_32b, opening_WipePicWidth, opening_WipePicHeight, 0, 0, 32, 16, 0, 0, 0, 0, 0, 0, 0);
            gSPScisTextureRectangle((*dl)++, (x + left) << 2, (y + top) << 2, (x + left + 32) << 2, (y + top + 16) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        }
        src = opening_WipePicWork + (x + y * opening_WipePicWidth);
        width = opening_WipePicWidth - x;
        gDPLoadTextureTile((*dl)++, src, G_IM_FMT_RGBA, G_IM_SIZ_32b, opening_WipePicWidth, opening_WipePicHeight, 0, 0, width, 16, 0, 0, 0, 0, 0, 0, 0);
        gSPScisTextureRectangle((*dl)++, (x + left) << 2, (y + top) << 2, (x + left + width) << 2, (y + top + 16) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    height = opening_WipePicHeight - y;
    for (x = 0; x < opening_WipePicWidth - 32; x += 32) {
        src = opening_WipePicWork + (x + y * opening_WipePicWidth);
        gDPLoadTextureTile((*dl)++, src, G_IM_FMT_RGBA, G_IM_SIZ_32b, opening_WipePicWidth, opening_WipePicHeight, 0, 0, 32, height, 0, 0, 0, 0, 0, 0, 0);
        gSPScisTextureRectangle((*dl)++, (x + left) << 2, (y + top) << 2, (x + left + 32) << 2, (y + top + height) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
    }
    src = opening_WipePicWork + (x + y * opening_WipePicWidth);
    width = opening_WipePicWidth - x;
    gDPLoadTextureTile((*dl)++, src, G_IM_FMT_RGBA, G_IM_SIZ_32b, opening_WipePicWidth, opening_WipePicHeight, 0, 0, width, height, 0, 0, 0, 0, 0, 0, 0);
    gSPScisTextureRectangle((*dl)++, (x + left) << 2, (y + top) << 2, (x + left + width) << 2, (y + top + height) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
}

// Creates the model that draws the cover.
s16 opening_WipePicHookCreate(void) {
    return Hu3DHookFuncCreate(0, opening_WipePicDraw, 6);
}

// Frees the cover.
void opening_WipePicFree(void) {
    if (opening_WipePicWork != NULL) {
        HuMemDelayedFree(opening_WipePicWork);
        HuMemDelayedFree(opening_WipePicMask);
        Hu3DModelKill(opening_WipePicHook);
        opening_WipePicWork = NULL;
    }
}

// Loads the cover and the shape of its hole.
void opening_WipePicLoad(void) {
    u8 *data;
    u8 *header;
    u8 *pixels;
    s32 height;
    s32 size;

    data = DataRead(0xE001B);
    header = data + (data[2] << 8) + data[3];
    size = (header[4] << 8) + header[5];
    opening_WipePicWidth = size;
    height = (header[6] << 8) + header[7];
    opening_WipePicHeight = height;
    pixels = data + (header[2] << 8) + header[3];
    size = size * height * 4;
    opening_WipePicWork = HuMemAllocTag(size, OM_OBJ_TAG);
    bcopy(pixels, opening_WipePicWork, size);
    DataClose(data);
    data = DataRead(0x1B);
    header = data + (data[2] << 8) + data[3];
    size = (header[4] << 8) + header[5];
    height = (header[6] << 8) + header[7];
    pixels = data + (header[2] << 8) + header[3];
    size = size * height;
    opening_WipePicMask = HuMemAllocTag(size, OM_OBJ_TAG);
    bcopy(pixels, opening_WipePicMask, size);
    DataClose(data);
}

// Shows the whole cover.
void opening_WipePicStart(void) {
    ColorRGBA *pixel;
    s32 i;

    opening_WipePicHook = opening_WipePicHookCreate();
    pixel = opening_WipePicWork;
    for (i = 0; i < opening_WipePicWidth * opening_WipePicHeight; i++) {
        pixel->a = 255;
        pixel++;
    }
}

// Loads a model with a loop and places it.
u16 opening_StageModelCreate(s32 file, f32 x, f32 y, f32 z, f32 scale, s32 attr) {
    u16 model = ModelRead3(file, attr);

    Hu3DModelDynamicFree(model);
    Hu3DModelPosSet(model, x, y, z);
    Hu3DModelScaleSet(model, scale, scale, scale);
    return model;
}

// Loads a model and places it.
u16 opening_ModelCreate(s32 file, f32 x, f32 y, f32 z, f32 scale, s32 attr) {
    u16 model = ModelRead3(file, attr);

    Hu3DModelPosSet(model, x, y, z);
    Hu3DModelScaleSet(model, scale, scale, scale);
    return model;
}

// Hides a model.
void opening_ModelHide(s16 model) {
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
}

// Shows a model.
void opening_ModelShow(s16 model) {
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
}

// Turns a figure to an angle.
void opening_ObjAngleSet(Object *obj, f32 angle) {
    f32 x = sindf(angle);

    HuVecCopyXYZ(&obj->rot, -x, 0.0f, cosdf(angle));
}

// Places a figure.
void opening_ObjPosSetXYZ(Object *obj, f32 x, f32 y, f32 z) {
    obj->coords.x = x;
    obj->coords.y = y;
    obj->coords.z = z;
}

// Places a figure at a vector.
void opening_ObjPosSet(Object *obj, Vec *pos) {
    obj->coords.x = pos->x;
    obj->coords.y = pos->y;
    obj->coords.z = pos->z;
}

// Lets a figure walk to a position.
void opening_ObjWalkStart(Object *obj, f32 x, f32 y, f32 z, s32 time) {
    Vec pos;

    HuVecCopyXYZ(&pos, x, y, z);
    MBTweenMoveCreate(0, &pos, time, obj);
}

// Lets a figure turn to a position.
void opening_ObjTurnStart(Object *obj, f32 x, f32 y, f32 z, f32 time) {
    Vec pos;

    HuVecCopyXYZ(&pos, x, y, z);
    MBTweenTurnCreate(0, &pos, time, obj);
}

// Turns a figure to a position at once.
void opening_ObjLookAt(Object *obj, f32 x, f32 y, f32 z) {
    Vec pos;

    HuVecCopyXYZ(&pos, x, y, z);
    pos.y = 0.0f;
    MBVecDirGet(&obj->coords, &pos, &obj->rot);
}

// Turns a figure in a direction at once.
void opening_ObjLookDir(Object *obj, f32 x, f32 y, f32 z) {
    Vec pos;

    HuVecCopyXYZ(&pos, x + obj->coords.x, y + obj->coords.y, z + obj->coords.z);
    pos.y = 0.0f;
    MBVecDirGet(&obj->coords, &pos, &obj->rot);
}

// Direction of an angle.
void opening_AngleToVec(f32 angle, Vec *out) {
    out->x = sindf(angle);
    out->y = 0.0f;
    out->z = cosdf(angle);
}

// Clears the walking figure.
void opening_WalkClear(void) {
    opening_WalkTask.obj = NULL;
}

// Empty function.
void opening_Nop1(void) {
}

// Empty function.
void opening_Nop2(void) {
}

// Clears the walking figure.
void opening_WalkEnd(void) {
    opening_WalkTask.obj = NULL;
}

// Waits for the A button.
void opening_DebugWait(void) {
    while (TRUE) {
        if (HuPadBtnDown[0] & A_BUTTON) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcVSleep();
}

// Moves the camera with controller 1 and prints its place.
void opening_DebugCameraControl(void) {
    Vec pos;
    char text[256];
    f32 zoom = MBCameraZoomGet();
    f32 stickX;
    f32 stickY;

    pos.x = opening_DebugCameraPos.x;
    pos.y = opening_DebugCameraPos.y;
    pos.z = opening_DebugCameraPos.z;
    while (TRUE) {
        if (HuPadBtnDown[0] & A_BUTTON) {
            break;
        }
        stickX = HuPadStkX[0];
        stickY = -HuPadStkY[0];
        pos.x += stickX * 0.05f;
        pos.y += stickY * 0.05f;
        if (HuPadBtn[0] & U_JPAD) {
            zoom += 0.01f;
        } else if (HuPadBtn[0] & D_JPAD) {
            zoom -= 0.01f;
        }
        MBCameraZoomSet(zoom);
        MBCameraPos3DSet(&pos);
        sprintf(text, "POS(%4.2f,%4.2f) SCALE%4.2f", pos.x, pos.y, zoom);
        DrawDebugText(64, 80, text);
        HuPrcVSleep();
    }
}

// nothing reads this vector, but the original data has it between the text above and the text of the functions below
const Vec opening_Unused11BE4 = { 0.0f, 0.0f, 0.0f };

// Creates the task of the opening scene.
Process *opening_SceneProcCreate(void) {
    return omAddPrcObj(opening_SceneProc, 0x5000, 0x2000, 0);
}

// Runs the opening scene, then ends.
void opening_SceneProc(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        opening_Sprites[i].active = FALSE;
    }
    Hu3DBGColorSet(0, 0, 0);
    Hu3DBackClearSet(1);
    opening_CameraTask = opening_CameraCreate();
    opening_SceneExec();
    HuPrcSleep(3);
    opening_NextOvlSet(OVL_BOOT_LOGOS, 1, 0x92);
    opening_End();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Text that the tables of this overlay point to
const char opening_Str_17[] = "17";
const char opening_Str_16[] = "16";
const char opening_Str_15[] = "15";
const char opening_Str_14[] = "14";
const char opening_Str_13[] = "13";
const char opening_Str_12[] = "12";
const char opening_Str_11[] = "11";
const char opening_Str_10[] = "10";
const char opening_Str_9[] = "9";
const char opening_Str_8[] = "8";
const char opening_Str_7[] = "7";
const char opening_Str_6[] = "6";
const char opening_Str_5[] = "5";
const char opening_Str_4[] = "4";
const char opening_Str_3[] = "3";
const char opening_Str_2[] = "2";
const char opening_Str_1[] = "1";
const char opening_Str_0[] = "0";
const char opening_Str_Empty[] = "";

// The opening scene.
void opening_SceneExec(void) {
    s32 motions[32];
    Vec2f screen;
    Vec pos;
    Vec spawnPos;
    Vec startPos;
    Vec from;
    Vec to;
    Vec ropePos;
    Vec riseStart;
    Vec riseEnd;
    Vec riseDist;
    Vec risePos;
    CharModelInfo *info;
    StageModelInfo *stage;
    omObjData *hangerObj;
    omObjData *spotObj;
    Process *process;
    f32 ratio;
    s32 alpha;
    s32 shownAlpha;
    s32 i;

    if (opening_PadIsInserted() == 0) {
        opening_SpriteCreate(0xE0017, 160, 161, &opening_Sprites[2]);
        opening_SpriteShow(&opening_Sprites[2]);
        opening_SpriteAttrClear(&opening_Sprites[2]);
        opening_SpriteAttrSet(&opening_Sprites[2], 8);
        SprPrioSet(opening_Sprites[2].group, 0, 0x26AC);
    }
    opening_MotionInit();
    opening_SpriteCreate(0xE0010, 160, 100, &opening_Sprites[0]);
    opening_SpriteShow(&opening_Sprites[0]);
    info = opening_ActorTbl;
    motions[0] = 2;
    motions[1] = opening_ActorTbl[ACTOR_MARIO].motions[0].file;
    motions[2] = opening_ActorTbl[ACTOR_MARIO].motions[1].file;
    opening_MotionLoad(ACTOR_MARIO, 2);
    opening_MotionLoad(ACTOR_MARIO, 3);
    opening_MotionLoad(ACTOR_MARIO, 4);
    opening_MotionLoad(ACTOR_MARIO, 5);
    opening_MotionLoad(ACTOR_MARIO, 6);
    opening_MotionLoad(ACTOR_MARIO, 7);
    opening_MotionLoad(ACTOR_MARIO, 8);
    opening_Actors[ACTOR_MARIO] = opening_ObjCreate(info->file, (opening_ActorTbl + ACTOR_MARIO)->flags, (opening_ActorTbl + ACTOR_MARIO)->scale, (opening_ActorTbl + ACTOR_MARIO)->shadowScale, motions);
    info++;
    HuVecCopyXYZ(&opening_Actors[ACTOR_MARIO]->coords, -500.0f, 0.0f, -160.0f);
    opening_ObjAngleSet(opening_Actors[ACTOR_MARIO], -90.0f);
    opening_FaceCharSet(opening_Actors[ACTOR_MARIO]->omObj1->model[0], ACTOR_MARIO, 0);
    motions[0] = 2;
    motions[1] = opening_ActorTbl[ACTOR_LUIGI].motions[0].file;
    motions[2] = opening_ActorTbl[ACTOR_LUIGI].motions[1].file;
    opening_MotionLoad(ACTOR_LUIGI, 2);
    opening_MotionLoad(ACTOR_LUIGI, 3);
    opening_MotionLoad(ACTOR_LUIGI, 4);
    opening_MotionLoad(ACTOR_LUIGI, 5);
    opening_MotionLoad(ACTOR_LUIGI, 6);
    opening_Actors[ACTOR_LUIGI] = opening_ObjCreate(info->file, (opening_ActorTbl + ACTOR_LUIGI)->flags, (opening_ActorTbl + ACTOR_LUIGI)->scale, (opening_ActorTbl + ACTOR_LUIGI)->shadowScale, motions);
    info++;
    HuVecCopyXYZ(&opening_Actors[ACTOR_LUIGI]->coords, 590.0f, 0.0f, -160.0f);
    opening_ObjAngleSet(opening_Actors[ACTOR_LUIGI], 90.0f);
    opening_FaceCharSet(opening_Actors[ACTOR_LUIGI]->omObj1->model[0], ACTOR_LUIGI, 0);
    motions[0] = 2;
    motions[1] = opening_ActorTbl[ACTOR_PEACH].motions[0].file;
    motions[2] = opening_ActorTbl[ACTOR_PEACH].motions[1].file;
    opening_MotionLoad(ACTOR_PEACH, 2);
    opening_MotionLoad(ACTOR_PEACH, 3);
    opening_MotionLoad(ACTOR_PEACH, 4);
    opening_Actors[ACTOR_PEACH] = opening_ObjCreate(info->file, (opening_ActorTbl + ACTOR_PEACH)->flags, (opening_ActorTbl + ACTOR_PEACH)->scale, (opening_ActorTbl + ACTOR_PEACH)->shadowScale, motions);
    info++;
    HuVecCopyXYZ(&opening_Actors[ACTOR_PEACH]->coords, -700.0f, 0.0f, -160.0f);
    opening_ObjAngleSet(opening_Actors[ACTOR_PEACH], -90.0f);
    opening_FaceCharSet(opening_Actors[ACTOR_PEACH]->omObj1->model[0], ACTOR_PEACH, 0);
    motions[0] = 2;
    motions[1] = opening_ActorTbl[ACTOR_YOSHI].motions[0].file;
    motions[2] = opening_ActorTbl[ACTOR_YOSHI].motions[1].file;
    opening_MotionLoad(ACTOR_YOSHI, 2);
    opening_MotionLoad(ACTOR_YOSHI, 3);
    opening_MotionLoad(ACTOR_YOSHI, 4);
    opening_MotionLoad(ACTOR_YOSHI, 5);
    opening_MotionLoad(ACTOR_YOSHI, 6);
    opening_MotionLoad(ACTOR_YOSHI, 7);
    opening_Actors[ACTOR_YOSHI] = opening_ObjCreate(info->file, (opening_ActorTbl + ACTOR_YOSHI)->flags, (opening_ActorTbl + ACTOR_YOSHI)->scale, (opening_ActorTbl + ACTOR_YOSHI)->shadowScale, motions);
    info++;
    HuVecCopyXYZ(&opening_Actors[ACTOR_YOSHI]->coords, 800.0f, 0.0f, -160.0f);
    opening_ObjAngleSet(opening_Actors[ACTOR_YOSHI], 90.0f);
    opening_FaceCharSet(opening_Actors[ACTOR_YOSHI]->omObj1->model[0], ACTOR_YOSHI, 0);
    motions[0] = 2;
    motions[1] = opening_ActorTbl[ACTOR_WARIO].motions[0].file;
    motions[2] = opening_ActorTbl[ACTOR_WARIO].motions[1].file;
    opening_MotionLoad(ACTOR_WARIO, 2);
    opening_MotionLoad(ACTOR_WARIO, 3);
    opening_MotionLoad(ACTOR_WARIO, 4);
    opening_MotionLoad(ACTOR_WARIO, 5);
    opening_MotionLoad(ACTOR_WARIO, 6);
    opening_MotionLoad(ACTOR_WARIO, 7);
    opening_MotionLoad(ACTOR_WARIO, 8);
    opening_MotionLoad(ACTOR_WARIO, 9);
    opening_MotionLoad(ACTOR_WARIO, 10);
    opening_MotionLoad(ACTOR_WARIO, 11);
    opening_MotionLoad(ACTOR_WARIO, 12);
    opening_MotionLoad(ACTOR_WARIO, 13);
    opening_MotionLoad(ACTOR_WARIO, 22);
    opening_MotionLoad(ACTOR_WARIO, 23);
    opening_MotionLoad(ACTOR_WARIO, 24);
    opening_MotionLoad(ACTOR_WARIO, 25);
    opening_Actors[ACTOR_WARIO] = opening_ObjCreate(info->file, (opening_ActorTbl + ACTOR_WARIO)->flags, (opening_ActorTbl + ACTOR_WARIO)->scale, (opening_ActorTbl + ACTOR_WARIO)->shadowScale, motions);
    info++;
    HuVecCopyXYZ(&opening_Actors[ACTOR_WARIO]->coords, 0.0f, 560.0f, 280.0f);
    opening_Actors[ACTOR_WARIO]->flags |= 1;
    opening_ObjAngleSet(opening_Actors[ACTOR_WARIO], 0.0f);
    opening_FaceCharSet(opening_Actors[ACTOR_WARIO]->omObj1->model[0], ACTOR_WARIO, 0);
    motions[0] = 2;
    motions[1] = opening_ActorTbl[ACTOR_DONKEY].motions[0].file;
    motions[2] = opening_ActorTbl[ACTOR_DONKEY].motions[1].file;
    opening_MotionLoad(ACTOR_DONKEY, 2);
    opening_MotionLoad(ACTOR_DONKEY, 3);
    opening_MotionLoad(ACTOR_DONKEY, 4);
    opening_Actors[ACTOR_DONKEY] = opening_ObjCreate(info->file, (opening_ActorTbl + ACTOR_DONKEY)->flags, (opening_ActorTbl + ACTOR_DONKEY)->scale, (opening_ActorTbl + ACTOR_DONKEY)->shadowScale, motions);
    info++;
    HuVecCopyXYZ(&opening_Actors[ACTOR_DONKEY]->coords, -950.0f, 0.0f, -160.0f);
    opening_ObjAngleSet(opening_Actors[ACTOR_DONKEY], -90.0f);
    opening_FaceCharSet(opening_Actors[ACTOR_DONKEY]->omObj1->model[0], ACTOR_DONKEY, 0);
    Hu3DModelDynamicFree(opening_Actors[ACTOR_DONKEY]->omObj1->model[0]);
    motions[0] = 4;
    motions[1] = opening_ActorTbl[ACTOR_TOAD].motions[0].file;
    motions[2] = opening_ActorTbl[ACTOR_TOAD].motions[1].file;
    motions[3] = opening_ActorTbl[ACTOR_TOAD].motions[2].file;
    motions[4] = opening_ActorTbl[ACTOR_TOAD].motions[3].file;
    opening_MotionLoad(ACTOR_TOAD, 4);
    opening_MotionLoad(ACTOR_TOAD, 9);
    opening_MotionLoad(ACTOR_TOAD, 5);
    opening_Actors[ACTOR_TOAD] = opening_ObjCreate(info->file, (opening_ActorTbl + ACTOR_TOAD)->flags, (opening_ActorTbl + ACTOR_TOAD)->scale, (opening_ActorTbl + ACTOR_TOAD)->shadowScale, motions);
    opening_ObjPosSetXYZ(opening_Actors[ACTOR_TOAD], 430.00003f, 0.0f, 209.99998f);
    opening_FaceSet1(opening_Actors[ACTOR_TOAD]->omObj1->model[0], 8, opening_ToadFace);
    Hu3DModelDynamicFree(opening_Actors[ACTOR_TOAD]->omObj1->model[0]);
    stage = opening_StageTbl;
    opening_StageModels.stage = opening_StageModelCreate(stage->file, 0.0f, 0.0f, 0.0f, 1.0f, 0x6A9);
    stage++;
    opening_StageModels.lift = opening_StageModelCreate(stage->file, 0.0f, -0.01f, 0.0f, 1.0f, 0x6A9);
    Hu3DModelPosSet(opening_StageModels.lift, 0.0f, 0.1f, 0.0f);
    Hu3DModelPosSet(opening_StageModels.lift, 0.0f, -3.7500002f, -0.0f);
    stage += 4;
    opening_StageModels.curtain = opening_StageModelCreate(stage->file, 0.0f, 0.0f, 0.0f, 1.0f, 0x6A9);
    stage++;
    opening_StageModels.curtainOpen = opening_StageModelCreate(stage->file, 0.0f, 0.0f, 0.0f, 1.0f, 0x6AD);
    opening_CanvasInit();
    opening_SpotColorSet(0, 0, 0, 128);
    Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_TOAD]->coords, &screen);
    opening_SpotShow(0, screen.x / 2.0f, screen.y / 2.0f, NULL);
    MBModelDispOff(opening_Actors[ACTOR_MARIO]);
    MBModelDispOff(opening_Actors[ACTOR_LUIGI]);
    MBModelDispOff(opening_Actors[ACTOR_PEACH]);
    MBModelDispOff(opening_Actors[ACTOR_YOSHI]);
    MBModelDispOff(opening_Actors[ACTOR_WARIO]);
    MBModelDispOff(opening_Actors[ACTOR_DONKEY]);
    MBMotionSet(opening_Actors[ACTOR_TOAD], 1, 2);
    opening_ObjLookDir(opening_Actors[ACTOR_TOAD], -1.0f, 0.0f, 0.0f);
    opening_ObjWalkStart(opening_Actors[ACTOR_TOAD], 350.0f, 0.0f, 209.99998f, 20);
    opening_SpotFollow(&opening_Actors[ACTOR_TOAD]->coords, 20);
    opening_ObjTurnStart(opening_Actors[ACTOR_TOAD], gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z, 10.0f);
    HuPrcSleep(10);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 0, 8, 8, 2);
    HuPrcSleep(10);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 2, 8, 8, 0);
    MBModelMotionWait(opening_Actors[ACTOR_TOAD]);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 0, 8, 8, 2);
    HuPrcSleep(20);
    opening_MusicNo = opening_MusicPlay(1);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 3, 8, 8, 2);
    // Toad begins the story and the curtain rises
    opening_MesExec(1218, 0, 1);
    HuPrcSleep(20);
    opening_FXPlay(206);
    opening_CurtainOpen(180);
    HuPrcSleep(100);
    opening_MesClose();
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 0, 8, 8, 2);
    opening_SpotFadeIn(128, 30);
    HuPrcSleep(50);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 3, 8, 8, 2);
    // Mario and his friends created a new world
    opening_MesTimerMotion(1219, 90);
    HuPrcSleep(60);
    Hu3DModelKill(opening_StageModels.curtain);
    Hu3DModelKill(opening_StageModels.curtainOpen);
    MBModelDispOn(opening_Actors[ACTOR_MARIO]);
    MBModelDispOn(opening_Actors[ACTOR_LUIGI]);
    MBModelDispOn(opening_Actors[ACTOR_YOSHI]);
    MBModelDispOn(opening_Actors[ACTOR_PEACH]);
    MBModelDispOn(opening_Actors[ACTOR_DONKEY]);
    MBMotionSet(opening_Actors[ACTOR_MARIO], 1, 2);
    MBMotionSet(opening_Actors[ACTOR_LUIGI], 1, 2);
    MBMotionSet(opening_Actors[ACTOR_YOSHI], 1, 2);
    MBMotionSet(opening_Actors[ACTOR_PEACH], 1, 2);
    MBMotionSet(opening_Actors[ACTOR_DONKEY], 1, 2);
    opening_ObjWalkStart(opening_Actors[ACTOR_MARIO], 0.0f, 0.0f, -0.0f, 80);
    opening_ObjWalkStart(opening_Actors[ACTOR_LUIGI], 100.0f, 0.0f, -0.0f, 80);
    opening_ObjWalkStart(opening_Actors[ACTOR_PEACH], -100.0f, 0.0f, -0.0f, 80);
    opening_ObjWalkStart(opening_Actors[ACTOR_YOSHI], 200.0f, 0.0f, -0.0f, 80);
    opening_ObjWalkStart(opening_Actors[ACTOR_DONKEY], -220.0f, 0.0f, -0.0f, 80);
    HuPrcSleep(40);
    HuPrcSleep(40);
    opening_ObjTurnStart(opening_Actors[ACTOR_MARIO], gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z, 16.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_LUIGI], gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z, 16.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_PEACH], gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z, 16.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_YOSHI], gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z, 16.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_DONKEY], gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z, 16.0f);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 3, 8, 8, 2);
    // the sign of Mario Land arrives
    opening_MesTimerMotion(1220, 120);
    HuPrcSleep(10);
    MBMotionShiftSet(opening_Actors[ACTOR_MARIO], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_LUIGI], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_YOSHI], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_PEACH], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_DONKEY], 0, 8, 8, 2);
    stage += 8;
    opening_StageModels.carrierRight = opening_StageModelCreate(stage->file, -150.0f, 950.0f, -0.0f, 1.0f, 0x6A9);
    stage++;
    opening_StageModels.carrierLeft = Hu3DModelLink(opening_StageModels.carrierRight);
    Hu3DModelPosSet(opening_StageModels.carrierLeft, 150.0f, 950.0f, -0.0f);
    Hu3DMotionAttrChange(opening_StageModels.carrierLeft, -1, HU3D_MOTATTR_LOOP);
    Hu3DMotionAttrChange(opening_StageModels.carrierRight, -1, HU3D_MOTATTR_LOOP);
    Hu3DModelRotSet(opening_StageModels.carrierLeft, 0.0f, 90.0f, 0.0f);
    Hu3DModelRotSet(opening_StageModels.carrierRight, 0.0f, -90.0f, 0.0f);
    Hu3DModelScaleSet(opening_StageModels.carrierLeft, 0.7f, 0.7f, 0.7f);
    Hu3DModelScaleSet(opening_StageModels.carrierRight, 0.7f, 0.7f, 0.7f);
    stage -= 6;
    HuVecCopyXYZ(&spawnPos, 0.0f, 370.0f, 230.0f);
    opening_StageModels.marioSign = opening_ModelCreate(stage->file, spawnPos.x, spawnPos.y, spawnPos.z, 1.0f, 0x6A9);
    opening_MarioSignStart();
    HuPrcSleep(110);
    HuPrcSleep(20);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 3, 8, 8, 2);
    // somebody does not like that name
    opening_MesTimerMotion(1221, 90);
    HuPrcSleep(40);
    opening_SpotHide(0);
    opening_SpotFadeOut(160, 5);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_WARIO]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_MARIO], pos.x, 0.0f, pos.z, 16.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_LUIGI], pos.x, 0.0f, pos.z, 16.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_PEACH], pos.x, 0.0f, pos.z, 16.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_YOSHI], pos.x, 0.0f, pos.z, 16.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_DONKEY], pos.x, 0.0f, pos.z, 16.0f);
    opening_MotionShiftSet(ACTOR_MARIO, 2, 8, 8, 2);
    opening_FaceSet1(opening_Actors[ACTOR_MARIO]->omObj1->model[0], 0, opening_MarioFaceA);
    HuPrcSleep(1);
    opening_MotionShiftSet(ACTOR_LUIGI, 2, 8, 8, 2);
    opening_FaceSet1(opening_Actors[ACTOR_LUIGI]->omObj1->model[0], 1, opening_LuigiFaceTbl[0]);
    HuPrcSleep(1);
    opening_MotionShiftSet(ACTOR_PEACH, 2, 8, 8, 2);
    opening_FaceSet1(opening_Actors[ACTOR_PEACH]->omObj1->model[0], 2, opening_PeachFaceA);
    HuPrcSleep(1);
    opening_MotionShiftSet(ACTOR_YOSHI, 2, 8, 8, 2);
    opening_FaceCharSet(opening_Actors[ACTOR_YOSHI]->omObj1->model[0], ACTOR_YOSHI, 0);
    HuPrcSleep(1);
    opening_MotionShiftSet(ACTOR_DONKEY, 2, 8, 8, 2);
    opening_FaceCharSet(opening_Actors[ACTOR_YOSHI]->omObj1->model[0], ACTOR_YOSHI, 0);
    HuPrcSleep(11);
    hangerObj = opening_HangerCreate();
    MBModelDispOn(opening_Actors[ACTOR_WARIO]);
    opening_MotionShiftSet(ACTOR_WARIO, 2, 8, 8, 2);
    opening_ObjWalkStart(opening_Actors[ACTOR_WARIO], 0.0f, 180.0f, 280.0f, 40);
    spotObj = opening_SpotFollowCreate();
    opening_ObjWalkStart(opening_Actors[ACTOR_MARIO], 60.000004f, 0.0f, -110.0f, 16);
    opening_ObjWalkStart(opening_Actors[ACTOR_LUIGI], 170.0f, 0.0f, -80.0f, 16);
    opening_ObjWalkStart(opening_Actors[ACTOR_PEACH], -140.0f, 0.0f, -90.0f, 16);
    opening_ObjWalkStart(opening_Actors[ACTOR_YOSHI], 260.0f, 0.0f, -20.0f, 16);
    opening_ObjWalkStart(opening_Actors[ACTOR_DONKEY], -220.0f, 0.0f, -40.0f, 16);
    MBMotionShiftSet(opening_Actors[ACTOR_MARIO], 1, 8, 8, 2);
    opening_FaceCharSet(opening_Actors[ACTOR_MARIO]->omObj1->model[0], ACTOR_MARIO, 0);
    HuPrcSleep(1);
    MBMotionShiftSet(opening_Actors[ACTOR_LUIGI], 1, 8, 8, 2);
    opening_FaceCharSet(opening_Actors[ACTOR_LUIGI]->omObj1->model[0], ACTOR_LUIGI, 0);
    HuPrcSleep(1);
    MBMotionShiftSet(opening_Actors[ACTOR_PEACH], 1, 8, 8, 2);
    opening_FaceCharSet(opening_Actors[ACTOR_PEACH]->omObj1->model[0], ACTOR_PEACH, 0);
    HuPrcSleep(1);
    MBMotionShiftSet(opening_Actors[ACTOR_YOSHI], 1, 8, 8, 2);
    HuPrcSleep(1);
    MBMotionShiftSet(opening_Actors[ACTOR_DONKEY], 1, 8, 8, 2);
    for (i = 0; i < 11; i++) {
        HuVecCopy3F(&pos, &opening_Actors[ACTOR_WARIO]->coords);
        opening_ObjLookAt(opening_Actors[ACTOR_MARIO], pos.x, pos.y, pos.z);
        opening_ObjLookAt(opening_Actors[ACTOR_LUIGI], pos.x, pos.y, pos.z);
        opening_ObjLookAt(opening_Actors[ACTOR_PEACH], pos.x, pos.y, pos.z);
        opening_ObjLookAt(opening_Actors[ACTOR_YOSHI], pos.x, pos.y, pos.z);
        opening_ObjLookAt(opening_Actors[ACTOR_DONKEY], pos.x, pos.y, pos.z);
        HuPrcVSleep();
    }
    opening_MotionShiftSet(ACTOR_MARIO, 2, 8, 8, 2);
    opening_FaceSet1(opening_Actors[ACTOR_MARIO]->omObj1->model[0], 0, opening_MarioFaceA);
    HuPrcSleep(1);
    opening_MotionShiftSet(ACTOR_LUIGI, 2, 8, 8, 2);
    opening_FaceSet1(opening_Actors[ACTOR_LUIGI]->omObj1->model[0], 1, opening_LuigiFaceTbl[0]);
    HuPrcSleep(1);
    opening_MotionShiftSet(ACTOR_PEACH, 2, 8, 8, 2);
    opening_FaceSet1(opening_Actors[ACTOR_PEACH]->omObj1->model[0], 2, opening_PeachFaceA);
    HuPrcSleep(1);
    opening_MotionShiftSet(ACTOR_YOSHI, 2, 8, 8, 2);
    HuPrcSleep(1);
    opening_MotionShiftSet(ACTOR_DONKEY, 2, 8, 8, 2);
    HuPrcSleep(16);
    HuPrcSleep(5);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 3, 8, 8, 2);
    // it is Wario, who comes down on the hanger
    opening_MesTimerMotion(1222, 90);
    opening_ObjWalkStart(opening_Actors[ACTOR_WARIO], 0.0f, 250.0f, 280.0f, 12);
    HuPrcSleep(12);
    opening_MotionShiftSet(ACTOR_WARIO, 3, 8, 8, 0);
    opening_FaceSet1(opening_Actors[ACTOR_WARIO]->omObj1->model[0], 4, opening_WarioFaceTbl[0]);
    MBModelMotionWait(opening_Actors[ACTOR_WARIO]);
    opening_MotionShiftSet(ACTOR_WARIO, 2, 8, 8, 2);
    HuPrcSleep(20);
    opening_MotionShiftSet(ACTOR_WARIO, 4, 8, 8, 0);
    opening_FaceSet1(opening_Actors[ACTOR_WARIO]->omObj1->model[0], 4, opening_WarioFaceTbl[2]);
    HuPrcSleep(48);
    opening_MarioSignExplodeStart();
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 3, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 3, 8, 8, 2);
    // he wants Wario Land and blows the sign of Mario up
    opening_MesTimerMotion(1223, 90);
    MBModelMotionWait(opening_Actors[ACTOR_WARIO]);
    opening_MotionShiftSet(ACTOR_WARIO, 2, 8, 8, 0);
    opening_FaceSet1(opening_Actors[ACTOR_WARIO]->omObj1->model[0], 4, opening_WarioFaceTbl[0]);
    MBModelMotionWait(opening_Actors[ACTOR_WARIO]);
    opening_ObjWalkStart(opening_Actors[ACTOR_WARIO], 0.0f, 200.0f, 280.0f, 16);
    HuPrcSleep(12);
    MBMotionShiftSet(opening_Actors[ACTOR_MARIO], 0, 8, 8, 2);
    opening_FaceCharSet(opening_Actors[ACTOR_MARIO]->omObj1->model[0], ACTOR_MARIO, 0);
    HuPrcSleep(1);
    MBMotionShiftSet(opening_Actors[ACTOR_LUIGI], 0, 8, 8, 2);
    opening_FaceCharSet(opening_Actors[ACTOR_LUIGI]->omObj1->model[0], ACTOR_LUIGI, 0);
    HuPrcSleep(1);
    MBMotionShiftSet(opening_Actors[ACTOR_PEACH], 0, 8, 8, 2);
    opening_FaceCharSet(opening_Actors[ACTOR_PEACH]->omObj1->model[0], ACTOR_PEACH, 0);
    HuPrcSleep(1);
    MBMotionShiftSet(opening_Actors[ACTOR_YOSHI], 0, 8, 8, 2);
    opening_FaceCharSet(opening_Actors[ACTOR_YOSHI]->omObj1->model[0], ACTOR_YOSHI, 0);
    MBMotionShiftSet(opening_Actors[ACTOR_DONKEY], 0, 8, 8, 2);
    HuPrcSleep(1);
    Hu3DModelRotSet(opening_StageModels.hanger, 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&startPos, &opening_Actors[ACTOR_WARIO]->coords);
    omDelObj(hangerObj);
    opening_MotionShiftSet(ACTOR_WARIO, 5, 8, 8, 0);
    opening_FaceCharSet(opening_Actors[ACTOR_WARIO]->omObj1->model[0], ACTOR_WARIO, 0);
    MBModelMotionWait(opening_Actors[ACTOR_WARIO]);
    opening_MotionShiftSet(ACTOR_WARIO, 23, 8, 8, 2);
    opening_ObjWalkStart(opening_Actors[ACTOR_WARIO], 0.0f, 0.0f, 240.00002f, 15);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_WARIO]->coords);
    HuPrcSleep(15);
    opening_MotionShiftSet(ACTOR_WARIO, 6, 8, 8, 0);
    MBModelMotionWait(opening_Actors[ACTOR_WARIO]);
    opening_MotionShiftSet(ACTOR_WARIO, 7, 8, 8, 2);
    opening_HangerLeave(startPos.x, startPos.y, startPos.z);
    omDelObj(spotObj);
    HuPrcSleep(3);
    opening_SpotFollowFadeIn(&opening_Actors[ACTOR_WARIO]->coords, 160, 30);
    opening_SpotHide(0);
    opening_MotionKill(ACTOR_MARIO, 2);
    opening_MotionKill(ACTOR_LUIGI, 2);
    opening_MotionKill(ACTOR_PEACH, 2);
    opening_MotionKill(ACTOR_YOSHI, 2);
    opening_MotionKill(ACTOR_WARIO, 5);
    opening_MotionKill(ACTOR_WARIO, 6);
    opening_MotionKill(ACTOR_WARIO, 2);
    opening_MotionKill(ACTOR_WARIO, 3);
    opening_MotionKill(ACTOR_WARIO, 4);
    opening_MotionKill(ACTOR_DONKEY, 2);
    stage = &opening_StageTbl[14];
    opening_StageModels.carrierRight = opening_StageModelCreate(stage->file, -150.0f, 1000.0f, -0.0f, 1.0f, 0x6A9);
    stage++;
    opening_StageModels.carrierLeft = opening_StageModelCreate(stage->file, 150.0f, 1000.0f, -0.0f, 1.0f, 0x6A9);
    Hu3DMotionAttrChange(opening_StageModels.carrierLeft, -1, HU3D_MOTATTR_LOOP);
    Hu3DMotionAttrChange(opening_StageModels.carrierRight, -1, HU3D_MOTATTR_LOOP);
    Hu3DModelRotSet(opening_StageModels.carrierLeft, 0.0f, 90.0f, 0.0f);
    Hu3DModelRotSet(opening_StageModels.carrierRight, 0.0f, -90.0f, 0.0f);
    Hu3DModelScaleSet(opening_StageModels.carrierLeft, 0.7f, 0.7f, 0.7f);
    Hu3DModelScaleSet(opening_StageModels.carrierRight, 0.7f, 0.7f, 0.7f);
    opening_WarioSignStart();
    HuPrcSleep(40);
    opening_MotionShiftSet(ACTOR_WARIO, 22, 8, 8, 0);
    opening_FaceSet1(opening_Actors[ACTOR_WARIO]->omObj1->model[0], 4, opening_WarioFaceTbl[8]);
    MBModelMotionWait(opening_Actors[ACTOR_WARIO]);
    opening_MotionShiftSet(ACTOR_WARIO, 25, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_MARIO], 1, 8, 8, 2);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_WARIO]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_MARIO], pos.x, pos.y, pos.z, 8.0f);
    HuPrcSleep(8);
    opening_ObjWalkStart(opening_Actors[ACTOR_MARIO], 110.0f, 0.0f, 190.0f, 16);
    HuPrcSleep(16);
    opening_ObjTurnStart(opening_Actors[ACTOR_MARIO], pos.x, pos.y, pos.z, 8.0f);
    HuPrcSleep(8);
    opening_MotionShiftSet(ACTOR_MARIO, 3, 8, 8, 0);
    opening_FaceSet1(opening_Actors[ACTOR_MARIO]->omObj1->model[0], 0, opening_MarioFaceB);
    HuPrcSleep(8);
    opening_MotionShiftSet(ACTOR_WARIO, 24, 8, 8, 0);
    opening_FaceSet1(opening_Actors[ACTOR_WARIO]->omObj1->model[0], 4, opening_WarioFaceTbl[4]);
    MBModelMotionWait(opening_Actors[ACTOR_MARIO]);
    opening_MotionShiftSet(ACTOR_MARIO, 4, 8, 8, 2);
    opening_FaceSet1(opening_Actors[ACTOR_MARIO]->omObj1->model[0], 0, opening_MarioFaceC);
    MBModelMotionWait(opening_Actors[ACTOR_WARIO]);
    MBMotionShiftSet(opening_Actors[ACTOR_WARIO], 1, 8, 8, 2);
    opening_FaceCharSet(opening_Actors[ACTOR_WARIO]->omObj1->model[0], ACTOR_WARIO, 0);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_MARIO]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_WARIO], pos.x, pos.y, pos.z, 8.0f);
    HuPrcSleep(8);
    MBMotionShiftSet(opening_Actors[ACTOR_WARIO], 0, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_LUIGI, 3, 8, 8, 2);
    opening_FaceSet1(opening_Actors[ACTOR_LUIGI]->omObj1->model[0], 1, opening_LuigiFaceTbl[2]);
    HuPrcSleep(30);
    MBMotionShiftSet(opening_Actors[ACTOR_LUIGI], 1, 8, 8, 2);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_MARIO]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_LUIGI], pos.x, pos.y, pos.z, 8.0f);
    HuPrcSleep(8);
    MBMotionShiftSet(opening_Actors[ACTOR_LUIGI], 1, 8, 8, 2);
    opening_ObjWalkStart(opening_Actors[ACTOR_LUIGI], 170.0f, 0.0f, 150.0f, 16);
    HuPrcSleep(16);
    opening_MotionShiftSet(ACTOR_LUIGI, 4, 8, 8, 2);
    opening_FaceSet1(opening_Actors[ACTOR_LUIGI]->omObj1->model[0], 1, opening_LuigiFaceTbl[4]);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_LUIGI]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_MARIO], pos.x, pos.y, pos.z, 16.0f);
    HuPrcSleep(16);
    opening_MotionShiftSet(ACTOR_MARIO, 5, 8, 8, 2);
    opening_FaceCharSet(opening_Actors[ACTOR_MARIO]->omObj1->model[0], ACTOR_MARIO, 0);
    HuPrcSleep(48);
    HuPrcSleep(3);
    MBMotionShiftSet(opening_Actors[ACTOR_WARIO], 1, 8, 8, 6);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_WARIO]->coords);
    opening_ObjWalkStart(opening_Actors[ACTOR_WARIO], pos.x - 50.0f, pos.y, pos.z, 20);
    HuPrcSleep(20);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_MARIO]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_WARIO], pos.x, pos.y, pos.z, 10.0f);
    HuPrcSleep(10);
    opening_MotionShiftSet(ACTOR_WARIO, 8, 8, 8, 0);
    MBModelMotionWait(opening_Actors[ACTOR_WARIO]);
    opening_ObjWalkStart(opening_Actors[ACTOR_WARIO], 100.0f, 0.0f, -70.0f, 18);
    opening_MotionShiftSet(ACTOR_WARIO, 9, 8, 8, 2);
    HuPrcSleep(2);
    opening_MotionShiftSet(ACTOR_MARIO, 6, 8, 8, 0);
    HuPrcSleep(3);
    opening_ObjWalkStart(opening_Actors[ACTOR_MARIO], 240.00002f, 0.0f, -170.0f, 8);
    opening_MotionShiftSet(ACTOR_LUIGI, 5, 8, 8, 0);
    opening_FaceSet1(opening_Actors[ACTOR_LUIGI]->omObj1->model[0], 1, opening_LuigiFaceTbl[6]);
    opening_ObjWalkStart(opening_Actors[ACTOR_LUIGI], 380.0f, 0.0f, -70.0f, 8);
    opening_MotionShiftSet(ACTOR_YOSHI, 3, 8, 8, 0);
    opening_ObjWalkStart(opening_Actors[ACTOR_YOSHI], 300.0f, 0.0f, -150.0f, 8);
    HuPrcSleep(3);
    opening_MotionShiftSet(ACTOR_WARIO, 10, 8, 8, 0);
    MBModelMotionWait(opening_Actors[ACTOR_WARIO]);
    opening_MotionShiftSet(ACTOR_WARIO, 11, 8, 8, 2);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_YOSHI]->coords);
    opening_ObjLookAt(opening_Actors[ACTOR_WARIO], pos.x, pos.y, pos.z);
    MBModelMotionWait(opening_Actors[ACTOR_YOSHI]);
    opening_MotionShiftSet(ACTOR_YOSHI, 4, 8, 8, 0);
    MBModelMotionWait(opening_Actors[ACTOR_YOSHI]);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_WARIO]->coords);
    opening_ObjLookAt(opening_Actors[ACTOR_YOSHI], pos.x, pos.y, pos.z);
    opening_MotionShiftSet(ACTOR_YOSHI, 5, 8, 8, 0);
    opening_MotionShiftSet(ACTOR_LUIGI, 6, 8, 8, 0);
    opening_MotionShiftSet(ACTOR_MARIO, 7, 8, 8, 0);
    MBModelMotionWait(opening_Actors[ACTOR_YOSHI]);
    MBMotionShiftSet(opening_Actors[ACTOR_YOSHI], 0, 8, 8, 2);
    MBModelMotionWait(opening_Actors[ACTOR_MARIO]);
    MBMotionShiftSet(opening_Actors[ACTOR_MARIO], 0, 8, 8, 2);
    MBModelMotionWait(opening_Actors[ACTOR_LUIGI]);
    MBMotionShiftSet(opening_Actors[ACTOR_LUIGI], 0, 8, 8, 2);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_WARIO]->coords);
    pos.z += 1.0f;
    opening_ObjTurnStart(opening_Actors[ACTOR_MARIO], pos.x, pos.y, pos.z, 16.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_LUIGI], pos.x, pos.y, pos.z, 16.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_YOSHI], pos.x, pos.y, pos.z, 16.0f);
    MBMotionShiftSet(opening_Actors[ACTOR_MARIO], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_LUIGI], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_YOSHI], 1, 8, 8, 2);
    HuPrcSleep(16);
    opening_ObjWalkStart(opening_Actors[ACTOR_MARIO], 150.0f, 0.0f, -200.00002f, 30);
    opening_ObjWalkStart(opening_Actors[ACTOR_LUIGI], 300.0f, 0.0f, -70.0f, 30);
    opening_ObjWalkStart(opening_Actors[ACTOR_YOSHI], 209.99998f, 0.0f, -120.00001f, 60);
    HuPrcSleep(30);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_WARIO]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_MARIO], pos.x, pos.y, pos.z, 15.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_LUIGI], pos.x, pos.y, pos.z, 15.0f);
    HuPrcSleep(15);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_PEACH]->coords);
    pos.z += -50.0f;
    opening_ObjWalkStart(opening_Actors[ACTOR_PEACH], pos.x, pos.y, pos.z, 15);
    opening_MotionShiftSet(ACTOR_MARIO, 8, 8, 8, 2);
    opening_FaceCharSet(opening_Actors[ACTOR_YOSHI]->omObj1->model[0], ACTOR_YOSHI, 11);
    opening_MotionShiftSet(ACTOR_LUIGI, 3, 8, 8, 2);
    opening_FaceSet1(opening_Actors[ACTOR_LUIGI]->omObj1->model[0], 1, opening_LuigiFaceTbl[2]);
    HuPrcSleep(15);
    opening_MotionShiftSet(ACTOR_YOSHI, 6, 8, 8, 2);
    opening_FaceSet1(opening_Actors[ACTOR_YOSHI]->omObj1->model[0], 3, opening_YoshiFaceA);
    opening_MotionShiftSet(ACTOR_WARIO, 12, 8, 8, 2);
    opening_FaceSet1(opening_Actors[ACTOR_WARIO]->omObj1->model[0], 4, opening_WarioFaceTbl[0]);
    HuVecCopyXYZ(&pos, -209.99998f, 0.0f, -40.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_DONKEY], pos.x, pos.y, pos.z, 8.0f);
    HuPrcSleep(8);
    MBMotionShiftSet(opening_Actors[ACTOR_DONKEY], 1, 8, 8, 2);
    opening_ObjWalkStart(opening_Actors[ACTOR_DONKEY], -50.0f, 0.0f, -40.0f, 30);
    HuPrcSleep(30);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_DONKEY]->coords);
    pos.x += 50.0;
    pos.z += 50.0;
    HuVecCopyXYZ(&pos, pos.x, pos.y, pos.z);
    opening_ObjTurnStart(opening_Actors[ACTOR_DONKEY], pos.x, pos.y, pos.z, 8.0f);
    HuPrcSleep(8);
    opening_MotionShiftSet(ACTOR_DONKEY, 3, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_PEACH, 4, 8, 8, 2);
    opening_FaceSet1(opening_Actors[ACTOR_PEACH]->omObj1->model[0], 2, opening_PeachFaceB);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_PEACH]->coords);
    pos.x += -50.0;
    opening_ObjTurnStart(opening_Actors[ACTOR_PEACH], pos.x, pos.y, pos.z, 8.0f);
    HuPrcSleep(8);
    opening_ObjWalkStart(opening_Actors[ACTOR_PEACH], pos.x, pos.y, pos.z, 20);
    HuPrcSleep(20);
    HuVecCopyXYZ(&pos, -390.0f, 0.0f, 200.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_PEACH], pos.x + 150.0f, pos.y, pos.z, 8.0f);
    HuPrcSleep(8);
    opening_ObjWalkStart(opening_Actors[ACTOR_PEACH], pos.x + 150.0f, pos.y, pos.z, 30);
    HuPrcSleep(30);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_DONKEY]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_PEACH], pos.x, pos.y, pos.z, 8.0f);
    HuPrcSleep(8);
    opening_MotionShiftSet(ACTOR_PEACH, 3, 8, 8, 2);
    opening_WarioSignFallStart();
    MBMotionShiftSet(opening_Actors[ACTOR_MARIO], 1, 8, 8, 2);
    opening_FaceSet1(opening_Actors[ACTOR_MARIO]->omObj1->model[0], 0, opening_MarioFaceD);
    MBMotionShiftSet(opening_Actors[ACTOR_LUIGI], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_YOSHI], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_DONKEY], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_WARIO], 1, 8, 8, 2);
    opening_ObjTurnStart(opening_Actors[ACTOR_MARIO], 130.0f, 0.0f, -170.0f, 10.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_YOSHI], 209.99998f, 0.0f, -120.00001f, 10.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_WARIO], 70.0f, 0.0f, -250.0f, 10.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_DONKEY], 10.0f, 0.0f, -130.0f, 10.0f);
    HuPrcSleep(10);
    opening_ObjWalkStart(opening_Actors[ACTOR_MARIO], 130.0f, 0.0f, -170.0f, 20);
    opening_ObjWalkStart(opening_Actors[ACTOR_YOSHI], 209.99998f, 0.0f, -120.00001f, 20);
    opening_ObjWalkStart(opening_Actors[ACTOR_WARIO], 70.0f, 0.0f, -250.0f, 20);
    opening_AngleToVec(0.0f, &pos);
    opening_ObjTurnStart(opening_Actors[ACTOR_MARIO], pos.x, 0.0f, pos.z, 16.0f);
    opening_AngleToVec(130.0f, &pos);
    opening_ObjTurnStart(opening_Actors[ACTOR_YOSHI], pos.x, 0.0f, pos.z, 16.0f);
    opening_AngleToVec(-140.0f, &pos);
    opening_ObjTurnStart(opening_Actors[ACTOR_WARIO], pos.x, 0.0f, pos.z, 16.0f);
    opening_AngleToVec(-45.0f, &pos);
    opening_ObjTurnStart(opening_Actors[ACTOR_DONKEY], pos.x, 0.0f, pos.z, 16.0f);
    HuPrcSleep(16);
    HuPrcSleep(44);
    opening_MotionShiftSet(ACTOR_MARIO, 8, 8, 8, 2);
    opening_FaceSet1(opening_Actors[ACTOR_MARIO]->omObj1->model[0], 0, opening_MarioFaceD);
    opening_MotionShiftSet(ACTOR_LUIGI, 3, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_YOSHI, 7, 8, 8, 2);
    opening_FaceCharSet(opening_Actors[ACTOR_YOSHI]->omObj1->model[0], ACTOR_YOSHI, 0);
    opening_MotionShiftSet(ACTOR_WARIO, 13, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_DONKEY, 4, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 3, 8, 8, 2);
    // the others argue who is the Super Star
    opening_MesTimerMotion(1224, 90);
    opening_MotionKill(ACTOR_MARIO, 3);
    opening_MotionKill(ACTOR_MARIO, 4);
    opening_MotionKill(ACTOR_MARIO, 5);
    opening_MotionKill(ACTOR_MARIO, 6);
    opening_MotionKill(ACTOR_MARIO, 7);
    HuPrcSleep(3);
    opening_MotionKill(ACTOR_LUIGI, 4);
    opening_MotionKill(ACTOR_LUIGI, 5);
    opening_MotionKill(ACTOR_LUIGI, 6);
    HuPrcSleep(3);
    opening_MotionKill(ACTOR_PEACH, 4);
    opening_MotionKill(ACTOR_YOSHI, 3);
    opening_MotionKill(ACTOR_YOSHI, 4);
    opening_MotionKill(ACTOR_YOSHI, 5);
    opening_MotionKill(ACTOR_YOSHI, 6);
    HuPrcSleep(3);
    opening_MotionKill(ACTOR_WARIO, 7);
    opening_MotionKill(ACTOR_WARIO, 22);
    opening_MotionKill(ACTOR_WARIO, 10);
    opening_MotionKill(ACTOR_WARIO, 12);
    opening_MotionKill(ACTOR_WARIO, 11);
    opening_MotionKill(ACTOR_WARIO, 8);
    opening_MotionKill(ACTOR_WARIO, 9);
    opening_MotionKill(ACTOR_WARIO, 23);
    opening_MotionKill(ACTOR_WARIO, 24);
    opening_MotionKill(ACTOR_WARIO, 25);
    HuPrcSleep(3);
    opening_MotionKill(ACTOR_DONKEY, 3);
    HuPrcSleep(8);
    opening_MotionLoad(ACTOR_MARIO, 9);
    opening_MotionLoad(ACTOR_MARIO, 10);
    opening_MotionLoad(ACTOR_MARIO, 11);
    HuPrcSleep(3);
    opening_MotionLoad(ACTOR_LUIGI, 7);
    opening_MotionLoad(ACTOR_LUIGI, 8);
    opening_MotionLoad(ACTOR_LUIGI, 9);
    HuPrcSleep(3);
    opening_MotionLoad(ACTOR_PEACH, 5);
    opening_MotionLoad(ACTOR_PEACH, 6);
    opening_MotionLoad(ACTOR_PEACH, 7);
    opening_MotionLoad(ACTOR_PEACH, 8);
    opening_MotionLoad(ACTOR_PEACH, 9);
    HuPrcSleep(3);
    opening_MotionLoad(ACTOR_YOSHI, 8);
    opening_MotionLoad(ACTOR_YOSHI, 9);
    opening_MotionLoad(ACTOR_YOSHI, 10);
    HuPrcSleep(3);
    opening_MotionLoad(ACTOR_WARIO, 14);
    opening_MotionLoad(ACTOR_WARIO, 15);
    opening_MotionLoad(ACTOR_WARIO, 16);
    HuPrcSleep(3);
    opening_MotionLoad(ACTOR_DONKEY, 5);
    opening_MotionLoad(ACTOR_DONKEY, 6);
    opening_MotionLoad(ACTOR_DONKEY, 7);
    HuPrcSleep(3);
    opening_FaceSet1(opening_Actors[ACTOR_PEACH]->omObj1->model[0], 2, opening_PeachFaceB);
    HuVecCopyXYZ(&pos, -350.0f, 0.0f, 200.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_PEACH], pos.x, pos.y, pos.z, 8.0f);
    HuPrcSleep(8);
    opening_ObjWalkStart(opening_Actors[ACTOR_PEACH], pos.x, pos.y, pos.z, 20);
    HuPrcSleep(20);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_MARIO]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_PEACH], pos.x, 0.0f, pos.z, 8.0f);
    HuPrcSleep(8);
    MBMotionShiftSet(opening_Actors[ACTOR_PEACH], 0, 8, 8, 2);
    HuPrcSleep(16);
    opening_SpotFadeOut(160, 16);
    HuVecCopy3F(&pos, &gCameraList->pos);
    MBMotionShiftSet(opening_Actors[ACTOR_PEACH], 1, 8, 8, 2);
    opening_ObjTurnStart(opening_Actors[ACTOR_PEACH], pos.x, 0.0f, pos.z, 8.0f);
    HuPrcSleep(8);
    MBMotionShiftSet(opening_Actors[ACTOR_PEACH], 0, 8, 8, 2);
    opening_MusicNo = opening_MusicPlay(64);
    Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_PEACH]->coords, &screen);
    opening_SpotShow(0, screen.x / 2.0f, screen.y / 2.0f, NULL);
    MBMotionShiftSet(opening_Actors[ACTOR_PEACH], 0, 8, 8, 2);
    HuPrcSleep(22);
    opening_MotionShiftSet(ACTOR_PEACH, 5, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 3, 8, 8, 2);
    // Peach has a name for all of them
    opening_MesTimerMotion(1225, 90);
    HuPrcSleep(30);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_PEACH]->coords);
    for (i = 0; i < 6; i++) {
        if (i != 2) {
            opening_ObjTurnStart(opening_Actors[i], pos.x, 0.0f, pos.z, 16.0f);
            MBMotionShiftSet(opening_Actors[i], 1, 8, 8, 2);
        }
    }
    opening_FaceCharSet(opening_Actors[ACTOR_MARIO]->omObj1->model[0], ACTOR_MARIO, 0);
    opening_FaceCharSet(opening_Actors[ACTOR_LUIGI]->omObj1->model[0], ACTOR_LUIGI, 0);
    opening_FaceCharSet(opening_Actors[ACTOR_PEACH]->omObj1->model[0], ACTOR_PEACH, 0);
    opening_FaceCharSet(opening_Actors[ACTOR_YOSHI]->omObj1->model[0], ACTOR_YOSHI, 0);
    opening_FaceCharSet(opening_Actors[ACTOR_WARIO]->omObj1->model[0], ACTOR_WARIO, 0);
    HuPrcSleep(16);
    for (i = 0; i < 6; i++) {
        if (i != 2) {
            MBMotionShiftSet(opening_Actors[i], 0, 8, 8, 2);
        }
    }
    HuPrcSleep(44);
    MBMotionShiftSet(opening_Actors[ACTOR_PEACH], 0, 8, 8, 2);
    HuPrcSleep(30);
    opening_SpotFollowFadeIn(&opening_Actors[ACTOR_PEACH]->coords, 160, 20);
    HuPrcSleep(8);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_MARIO]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_PEACH], pos.x, 0.0f, pos.z, 8.0f);
    MBMotionShiftSet(opening_Actors[ACTOR_PEACH], 1, 8, 16, 2);
    HuPrcSleep(8);
    MBMotionShiftSet(opening_Actors[ACTOR_PEACH], 0, 8, 16, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 3, 8, 8, 2);
    // the others agree
    opening_MesExec(1226, 0, 1);
    HuPrcSleep(90);
    opening_MesClose();
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_PEACH], 1, 8, 8, 2);
    opening_ObjTurnStart(opening_Actors[ACTOR_PEACH], -270.0f, 0.0f, 209.99998f, 16.0f);
    HuPrcSleep(16);
    opening_ObjWalkStart(opening_Actors[ACTOR_PEACH], -270.0f, 0.0f, 209.99998f, 20);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_PEACH]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_PEACH], pos.x, pos.y, pos.z + 1.0f, 16.0f);
    HuPrcSleep(16);
    MBMotionShiftSet(opening_Actors[ACTOR_PEACH], 0, 8, 8, 2);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_PEACH]->coords);
    to.x = pos.x + 40.0f;
    to.y = 520.0f;
    to.z = pos.z + 50.0f;
    HuVecCopy3F(&from, &to);
    from.y = to.y + 600.0f;
    opening_StageModels.rope = opening_StageModelCreate(opening_StageTbl[8].file, from.x, from.y, from.z, 1.0f, 0x6A9);
    for (i = 0; i < 30; i++) {
        ratio = i * 0.033333335f;
        HuVecCopyXYZ(&ropePos, from.x, ((to.y - from.y) * ratio) + from.y, from.z);
        Hu3DModelPosSet(opening_StageModels.rope, ropePos.x, ropePos.y, ropePos.z);
        HuPrcVSleep();
    }
    HuPrcSleep(40);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 3, 8, 8, 2);
    // she pulls the rope, but her own name is on the sign
    opening_MesExec(1227, 0, 1);
    HuPrcSleep(60);
    opening_MesClose();
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 0, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_PEACH, 6, 8, 8, 0);
    opening_FaceSet1(opening_Actors[ACTOR_PEACH]->omObj1->model[0], 2, opening_PeachFaceC);
    HuPrcSleep(Hu3DMotionData[opening_MotionGet(ACTOR_PEACH, 6)].length - 76);
    HuVecCopy3F(&from, &ropePos);
    HuVecCopy3F(&to, &from);
    to.y -= 40.0f;
    for (i = 0; i < 10; i++) {
        ratio = i * 0.1f;
        HuVecCopyXYZ(&ropePos, ((to.x - from.x) * ratio) + from.x, ((to.y - from.y) * ratio) + from.y, ((to.z - from.z) * ratio) + from.z);
        Hu3DModelPosSet(opening_StageModels.rope, ropePos.x, ropePos.y, ropePos.z);
        HuPrcVSleep();
    }
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 0, 8, 8, 2);
    MBModelMotionWait(opening_Actors[ACTOR_PEACH]);
    MBMotionShiftSet(opening_Actors[ACTOR_PEACH], 0, 8, 8, 2);
    opening_PeachSignStart();
    HuPrcSleep(20);
    omSetTra(opening_RopeLeaveStart(), ropePos.x, ropePos.y, ropePos.z);
    HuPrcSleep(30);
    opening_MotionShiftSet(ACTOR_PEACH, 7, 8, 8, 0);
    opening_FaceSet1(opening_Actors[ACTOR_PEACH]->omObj1->model[0], 2, opening_PeachFaceD);
    HuPrcSleep(30);
    MBModelMotionWait(opening_Actors[ACTOR_PEACH]);
    opening_MotionShiftSet(ACTOR_PEACH, 8, 8, 8, 2);
    HuPrcSleep(3);
    opening_MotionShiftSet(ACTOR_MARIO, 9, 8, 8, 0);
    HuPrcSleep(2);
    opening_MotionShiftSet(ACTOR_LUIGI, 7, 8, 8, 0);
    HuPrcSleep(1);
    opening_MotionShiftSet(ACTOR_YOSHI, 8, 8, 8, 0);
    opening_FaceSet1(opening_Actors[ACTOR_YOSHI]->omObj1->model[0], 3, opening_YoshiFaceB);
    HuPrcSleep(3);
    opening_MotionShiftSet(ACTOR_WARIO, 14, 8, 8, 0);
    HuPrcSleep(3);
    opening_MotionShiftSet(ACTOR_DONKEY, 5, 8, 8, 0);
    opening_MotionShiftSet(ACTOR_TOAD, 4, 8, 8, 0);
    MBModelMotionWait(opening_Actors[ACTOR_TOAD]);
    opening_MotionShiftSet(ACTOR_MARIO, 10, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_LUIGI, 8, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_YOSHI, 9, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_WARIO, 15, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_DONKEY, 6, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_TOAD, 9, 8, 8, 2);
    HuPrcSleep(60);
    opening_MotionShiftSet(ACTOR_TOAD, 5, 8, 8, 0);
    opening_MotionShiftSet(ACTOR_MARIO, 11, 0, 8, 0);
    opening_FaceCharSet(opening_Actors[ACTOR_MARIO]->omObj1->model[0], ACTOR_MARIO, 0);
    opening_MotionShiftSet(ACTOR_LUIGI, 9, 8, 8, 0);
    opening_MotionShiftSet(ACTOR_YOSHI, 10, 8, 8, 0);
    opening_FaceCharSet(opening_Actors[ACTOR_YOSHI]->omObj1->model[0], ACTOR_YOSHI, 0);
    opening_MotionShiftSet(ACTOR_WARIO, 16, 8, 8, 0);
    opening_FaceCharSet(opening_Actors[ACTOR_WARIO]->omObj1->model[0], ACTOR_WARIO, 0);
    opening_MotionShiftSet(ACTOR_DONKEY, 7, 8, 8, 0);
    MBModelMotionWait(opening_Actors[ACTOR_TOAD]);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 0, 8, 8, 2);
    MBModelMotionWait(opening_Actors[ACTOR_YOSHI]);
    MBMotionShiftSet(opening_Actors[ACTOR_MARIO], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_LUIGI], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_YOSHI], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_WARIO], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_DONKEY], 0, 8, 8, 2);
    process = opening_PeachSignRiseStart();
    for (i = 0; i < 6; i++) {
        if (i != 5) {
            MBMotionShiftSet(opening_Actors[i], 1, 8, 8, 2);
        }
    }
    opening_ObjTurnStart(opening_Actors[ACTOR_MARIO], 130.0f, 0.0f, -170.0f, 16.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_LUIGI], 170.0f, 0.0f, -10.0f, 16.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_YOSHI], 209.99998f, 0.0f, -120.00001f, 16.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_WARIO], 50.0f, 0.0f, -0.0f, 16.0f);
    HuVecCopyXYZ(&pos, 170.0f, 0.0f, -10.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_PEACH], pos.x, pos.y, pos.z, 16.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_DONKEY], pos.x, pos.y, pos.z, 16.0f);
    HuPrcSleep(16);
    opening_ObjWalkStart(opening_Actors[ACTOR_MARIO], 130.0f, 0.0f, -170.0f, 10);
    opening_ObjWalkStart(opening_Actors[ACTOR_LUIGI], 170.0f, 0.0f, -10.0f, 10);
    opening_ObjWalkStart(opening_Actors[ACTOR_PEACH], -190.0f, 0.0f, -70.0f, 10);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_YOSHI]->coords);
    opening_ObjWalkStart(opening_Actors[ACTOR_YOSHI], pos.x + 10.0f, pos.y, -120.00001f, 10);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_WARIO]->coords);
    opening_ObjWalkStart(opening_Actors[ACTOR_WARIO], pos.x - 20.0, pos.y, pos.z, 10);
    HuPrcSleep(10);
    opening_MotionShiftSet(ACTOR_MARIO, 8, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_LUIGI, 3, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_PEACH, 9, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_YOSHI, 7, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_WARIO, 13, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_DONKEY, 4, 8, 8, 2);
    HuPrcSleep(30);
    HuVecCopy3F(&pos, &gCameraList->pos);
    opening_ObjTurnStart(opening_Actors[ACTOR_TOAD], pos.x, pos.y, pos.z, 8.0f);
    HuPrcSleep(8);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 3, 8, 8, 2);
    // the argument goes on
    opening_MesTimerMotion(1228, 90);
    HuPrcSleep(20);
    HuPrcKill(process);
    stage = &opening_StageTbl[2];
    opening_StageModels.sideCurtains = opening_StageModelCreate(stage->file, 0.0f, 0.0f, 0.0f, 1.0f, 0x6A9);
    stage += 2;
    opening_StageModels.sideCurtainsOpenA = opening_StageModelCreate(stage->file, 0.0f, 0.0f, 0.0f, 1.0f, 0x6AD);
    stage--;
    opening_StageModels.sideCurtainsOpenB = opening_StageModelCreate(stage->file, 0.0f, 0.0f, 0.0f, 1.0f, 0x6AD);
    opening_SideCurtainClose(120);
    HuPrcSleep(80);
    opening_SpotFollowFadeOut(&opening_Actors[ACTOR_TOAD]->coords, 160, 30);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 1, 8, 8, 2);
    opening_ObjTurnStart(opening_Actors[ACTOR_TOAD], 0.0f, 0.0f, 209.99998f, 16.0f);
    HuPrcSleep(16);
    opening_ObjWalkStart(opening_Actors[ACTOR_TOAD], 0.0f, 0.0f, 209.99998f, 32);
    opening_SpotFollow(&opening_Actors[ACTOR_TOAD]->coords, 22);
    // the side curtains close and the scene changes to the castle of Bowser
    opening_MesTimer(1229, 120);
    opening_SpotFollow(&opening_Actors[ACTOR_TOAD]->coords, 10);
    HuVecCopy3F(&pos, &gCameraList->pos);
    opening_ObjTurnStart(opening_Actors[ACTOR_TOAD], pos.x, 0.0f, pos.z, 8.0f);
    HuPrcSleep(8);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 0, 8, 8, 2);
    HuPrcSleep(22);
    HuPrcSleep(6);
    for (i = 0; i < 6; i++) {
        MBModelKill(opening_Actors[i]);
    }
    opening_FaceAnimKill1(0);
    opening_FaceAnimKill1(1);
    opening_FaceAnimKill1(2);
    opening_FaceAnimKill1(3);
    opening_FaceAnimKill1(4);
    opening_FaceAnimKill1(5);
    HuPrcSleep(3);
    info = &opening_ActorTbl[ACTOR_BOWSER];
    motions[0] = 6;
    motions[1] = opening_ActorTbl[ACTOR_BOWSER].motions[0].file;
    motions[2] = opening_ActorTbl[ACTOR_BOWSER].motions[1].file;
    motions[3] = opening_ActorTbl[ACTOR_BOWSER].motions[2].file;
    motions[4] = opening_ActorTbl[ACTOR_BOWSER].motions[3].file;
    motions[5] = opening_ActorTbl[ACTOR_BOWSER].motions[4].file;
    motions[6] = opening_ActorTbl[ACTOR_BOWSER].motions[5].file;
    opening_Actors[ACTOR_BOWSER] = opening_ObjCreate(info->file, (opening_ActorTbl + ACTOR_BOWSER)->flags, (opening_ActorTbl + ACTOR_BOWSER)->scale, (opening_ActorTbl + ACTOR_BOWSER)->shadowScale, motions);
    info--;
    HuVecCopyXYZ(&opening_Actors[ACTOR_BOWSER]->coords, 0.0f, -300.0f, -190.0f);
    opening_ObjAngleSet(opening_Actors[ACTOR_BOWSER], 0.0f);
    HuPrcSleep(3);
    motions[0] = 3;
    motions[1] = opening_ActorTbl[ACTOR_KOOPA].motions[0].file;
    motions[2] = opening_ActorTbl[ACTOR_KOOPA].motions[1].file;
    motions[3] = opening_ActorTbl[ACTOR_KOOPA].motions[2].file;
    opening_MotionLoad(ACTOR_KOOPA, 3);
    opening_MotionLoad(ACTOR_KOOPA, 4);
    opening_MotionLoad(ACTOR_KOOPA, 5);
    opening_MotionLoad(ACTOR_KOOPA, 6);
    opening_Actors[ACTOR_KOOPA] = opening_ObjCreate(info->file, (opening_ActorTbl + ACTOR_KOOPA)->flags, (opening_ActorTbl + ACTOR_KOOPA)->scale, (opening_ActorTbl + ACTOR_KOOPA)->shadowScale, motions);
    HuVecCopyXYZ(&opening_Actors[ACTOR_KOOPA]->coords, -650.0f, 0.0f, 160.0f);
    opening_ObjAngleSet(opening_Actors[ACTOR_KOOPA], -90.0f);
    opening_FaceSet1(opening_Actors[ACTOR_KOOPA]->omObj1->model[0], 6, opening_KoopaFaceA);
    opening_SpriteKill(&opening_Sprites[0]);
    HuPrcSleep(8);
    opening_SpriteCreate(0xE0011, 160, 100, &opening_Sprites[0]);
    opening_SpriteShow(&opening_Sprites[0]);
    opening_StageModels.shine = opening_StageModelCreate(opening_StageTbl[13].file, 0.0f, 0.0f, 0.0f, 1.0f, 0x6A9);
    Hu3DModelTPLvlSet(opening_StageModels.shine, 0);
    Hu3DModelAttrChange(opening_StageModels.shine, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    opening_MotionLoad(ACTOR_TOAD, 11);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 1, 8, 8, 2);
    opening_ObjTurnStart(opening_Actors[ACTOR_TOAD], 350.0f, 0.0f, 209.99998f, 16.0f);
    HuPrcSleep(16);
    opening_ObjWalkStart(opening_Actors[ACTOR_TOAD], 350.0f, 0.0f, 209.99998f, 32);
    opening_SpotFollow(&opening_Actors[ACTOR_TOAD]->coords, 32);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 1, 8, 8, 2);
    HuVecCopy3F(&pos, &gCameraList->pos);
    opening_ObjTurnStart(opening_Actors[ACTOR_TOAD], pos.x, 0.0f, pos.z, 16.0f);
    HuPrcSleep(16);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 0, 8, 8, 2);
    opening_SpotFadeIn(160, 30);
    opening_SpotHide(0);
    for (i = 0; i < 8; i++) {
        ratio = i * 4.0f;
        opening_SpotColorSet(255, 0, 0, ratio);
        HuPrcVSleep();
    }
    Hu3DModelPosSet(opening_StageModels.lift, 0.0f, opening_Actors[ACTOR_BOWSER]->coords.y, 0.0f);
    opening_SideCurtainOpen(80);
    HuPrcSleep(90);
    Hu3DModelKill(opening_StageModels.sideCurtains);
    Hu3DModelKill(opening_StageModels.sideCurtainsOpenA);
    Hu3DModelKill(opening_StageModels.sideCurtainsOpenB);
    Hu3DModelAttrChange(opening_StageModels.shine, HU3D_ATTR_DISPOFF, 0);
    Hu3DModelTPLvlSet(opening_StageModels.shine, 0);
    MBMotionSet(opening_Actors[ACTOR_BOWSER], 1, 0);
    opening_FaceSet2(opening_Actors[ACTOR_BOWSER]->omObj1->model[0], 9, opening_BowserFaceB);
    HuVecCopy3F(&riseStart, &opening_Actors[ACTOR_BOWSER]->coords);
    HuVecCopy3F(&riseEnd, &riseStart);
    riseEnd.y = 0.0f;
    HuVecSubtract(&riseDist, &riseEnd, &riseStart);
    for (i = 0; i < 80; i++) {
        ratio = i * 0.0125f;
        HuVecCopyXYZ(&risePos, (ratio * riseDist.x) + riseStart.x, (ratio * riseDist.y) + riseStart.y, (ratio * riseDist.z) + riseStart.z);
        opening_ObjPosSetXYZ(opening_Actors[ACTOR_BOWSER], risePos.x, risePos.y, risePos.z);
        Hu3DModelPosSet(opening_StageModels.lift, 0.0f, risePos.y, 0.0f);
        Hu3DModelScaleSet(opening_StageModels.shine, 1.0f, (ratio * 0.9f) + 0.1f, 1.0f);
        HuPrcVSleep();
    }
    // Bowser rises from the floor
    opening_MesTimerMotion(1230, 105);
    opening_MotionShiftSet(ACTOR_TOAD, 11, 8, 8, 0);
    MBModelMotionWait(opening_Actors[ACTOR_BOWSER]);
    MBMotionSet(opening_Actors[ACTOR_BOWSER], 0, 2);
    MBModelMotionWait(opening_Actors[ACTOR_TOAD]);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 3, 8, 8, 2);
    for (i = 0; i < 30; i++) {
        ratio = i * 0.033333335f;
        Hu3DModelScaleSet(opening_StageModels.shine, 1.0f, (1.0f - ratio) * 0.9f + 0.1f, 1.0f);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(opening_StageModels.shine, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelKill(opening_StageModels.shine);
    HuPrcSleep(30);
    MBMotionShiftSet(opening_Actors[ACTOR_BOWSER], 2, 8, 16, 0);
    MBModelMotionWait(opening_Actors[ACTOR_BOWSER]);
    MBMotionShiftSet(opening_Actors[ACTOR_BOWSER], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 1, 8, 8, 2);
    opening_ObjWalkStart(opening_Actors[ACTOR_KOOPA], -350.0f, 0.0f, 160.0f, 36);
    HuPrcSleep(4);
    MBMotionShiftSet(opening_Actors[ACTOR_BOWSER], 3, 8, 16, 2);
    opening_FaceSet2(opening_Actors[ACTOR_BOWSER]->omObj1->model[0], 9, opening_BowserFaceA);
    HuPrcSleep(16);
    opening_BowserFireStart();
    HuPrcSleep(16);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 0, 8, 8, 2);
    HuPrcSleep(30);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 1, 8, 8, 2);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_BOWSER]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_KOOPA], pos.x, 0.0f, pos.z, 8.0f);
    HuPrcSleep(8);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 0, 8, 8, 2);
    HuPrcSleep(6);
    opening_MotionShiftSet(ACTOR_KOOPA, 3, 8, 16, 2);
    HuPrcSleep(35);
    HuPrcSleep(75);
    HuPrcSleep(20);
    stage = &opening_StageTbl[2];
    opening_StageModels.sideCurtains = opening_StageModelCreate(stage->file, 0.0f, 0.0f, 0.0f, 1.0f, 0x6A9);
    stage += 2;
    opening_StageModels.sideCurtainsOpenA = opening_StageModelCreate(stage->file, 0.0f, 0.0f, 0.0f, 1.0f, 0x6AD);
    stage--;
    opening_StageModels.sideCurtainsOpenB = opening_StageModelCreate(stage->file, 0.0f, 0.0f, 0.0f, 1.0f, 0x6AD);
    opening_SideCurtainClose(60);
    HuPrcSleep(10);
    for (i = 0; i < 33; i++) {
        ratio = 32 - i;
        opening_SpotColorSet(255, 0, 0, ratio);
        HuPrcVSleep();
    }
    for (i = 0; i < 30; i++) {
        ratio = i * 5.3333335f;
        opening_SpotColorSet(0, 0, 0, ratio);
        Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_KOOPA]->coords, &screen);
        opening_SpotShow(0, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    opening_MusicNo = opening_MusicPlay(65);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 0, 8, 8, 2);
    HuPrcSleep(20);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 2, 8, 8, 2);
    HuVecCopy3F(&pos, &gCameraList->pos);
    opening_ObjTurnStart(opening_Actors[ACTOR_KOOPA], pos.x, 0.0f, pos.z, 16.0f);
    HuPrcSleep(16);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 3, 8, 8, 2);
    // a Koopa Troopa saw him and runs to warn the others
    opening_MesTimerMotion(1231, 120);
    HuPrcSleep(30);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_KOOPA]->coords);
    pos.x += 500.0f;
    opening_ObjTurnStart(opening_Actors[ACTOR_KOOPA], pos.x, 0.0f, pos.z, 16.0f);
    HuPrcSleep(16);
    opening_ObjWalkStart(opening_Actors[ACTOR_KOOPA], 230.0f, 0.0f, 160.0f, 60);
    opening_SpotFollow(&opening_Actors[ACTOR_KOOPA]->coords, 60);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_KOOPA]->coords);
    pos.z += 4.0f;
    opening_ObjTurnStart(opening_Actors[ACTOR_KOOPA], pos.x, 0.0f, pos.z, 16.0f);
    HuPrcSleep(16);
    MBModelKill(opening_Actors[ACTOR_BOWSER]);
    opening_FaceAnimKill2(9);
    opening_MotionKill(ACTOR_MARIO, 9);
    opening_MotionKill(ACTOR_MARIO, 10);
    opening_MotionKill(ACTOR_MARIO, 11);
    opening_MotionKill(ACTOR_LUIGI, 7);
    opening_MotionKill(ACTOR_LUIGI, 8);
    opening_MotionKill(ACTOR_LUIGI, 9);
    opening_MotionKill(ACTOR_PEACH, 5);
    opening_MotionKill(ACTOR_PEACH, 6);
    opening_MotionKill(ACTOR_PEACH, 7);
    opening_MotionKill(ACTOR_PEACH, 8);
    opening_MotionKill(ACTOR_PEACH, 3);
    opening_MotionKill(ACTOR_YOSHI, 8);
    opening_MotionKill(ACTOR_YOSHI, 9);
    opening_MotionKill(ACTOR_YOSHI, 10);
    opening_MotionKill(ACTOR_WARIO, 14);
    opening_MotionKill(ACTOR_WARIO, 15);
    opening_MotionKill(ACTOR_WARIO, 16);
    opening_MotionKill(ACTOR_DONKEY, 5);
    opening_MotionKill(ACTOR_DONKEY, 6);
    opening_MotionKill(ACTOR_DONKEY, 7);
    opening_MotionKill(ACTOR_TOAD, 11);
    opening_MotionKill(ACTOR_TOAD, 4);
    opening_MotionKill(ACTOR_TOAD, 9);
    opening_MotionKill(ACTOR_TOAD, 5);
    HuPrcSleep(3);
    opening_SpriteKill(&opening_Sprites[0]);
    HuPrcSleep(3);
    opening_SpriteCreate(0xE0010, 160, 100, &opening_Sprites[0]);
    opening_SpriteShow(&opening_Sprites[0]);
    info = opening_ActorTbl;
    motions[0] = 2;
    motions[1] = opening_ActorTbl[ACTOR_MARIO].motions[0].file;
    motions[2] = opening_ActorTbl[ACTOR_MARIO].motions[1].file;
    opening_Actors[ACTOR_MARIO] = opening_ObjCreate(info->file, (opening_ActorTbl + ACTOR_MARIO)->flags, (opening_ActorTbl + ACTOR_MARIO)->scale, (opening_ActorTbl + ACTOR_MARIO)->shadowScale, motions);
    info++;
    HuVecCopyXYZ(&opening_Actors[ACTOR_MARIO]->coords, 130.0f, 0.0f, -170.0f);
    opening_ObjAngleSet(opening_Actors[ACTOR_MARIO], 0.0f);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_MARIO, 12);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_MARIO, 13);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_MARIO, 14);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_MARIO, 15);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_MARIO, 16);
    opening_MotionLoad(ACTOR_MARIO, 17);
    HuPrcSleep(1);
    motions[0] = 2;
    motions[1] = opening_ActorTbl[ACTOR_LUIGI].motions[0].file;
    motions[2] = opening_ActorTbl[ACTOR_LUIGI].motions[1].file;
    opening_Actors[ACTOR_LUIGI] = opening_ObjCreate(info->file, (opening_ActorTbl + ACTOR_LUIGI)->flags, (opening_ActorTbl + ACTOR_LUIGI)->scale, (opening_ActorTbl + ACTOR_LUIGI)->shadowScale, motions);
    info++;
    HuVecCopyXYZ(&opening_Actors[ACTOR_LUIGI]->coords, 270.0f, 0.0f, -10.0f);
    opening_ObjAngleSet(opening_Actors[ACTOR_LUIGI], 60.0f);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_LUIGI, 10);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_LUIGI, 11);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_LUIGI, 12);
    opening_MotionLoad(ACTOR_LUIGI, 13);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_LUIGI, 14);
    opening_MotionLoad(ACTOR_LUIGI, 15);
    HuPrcSleep(1);
    motions[0] = 2;
    motions[1] = opening_ActorTbl[ACTOR_PEACH].motions[0].file;
    motions[2] = opening_ActorTbl[ACTOR_PEACH].motions[1].file;
    opening_Actors[ACTOR_PEACH] = opening_ObjCreate(info->file, (opening_ActorTbl + ACTOR_PEACH)->flags, (opening_ActorTbl + ACTOR_PEACH)->scale, (opening_ActorTbl + ACTOR_PEACH)->shadowScale, motions);
    info++;
    HuVecCopyXYZ(&opening_Actors[ACTOR_PEACH]->coords, -130.0f, 0.0f, -120.00001f);
    opening_ObjAngleSet(opening_Actors[ACTOR_PEACH], -62.0f);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_PEACH, 10);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_PEACH, 11);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_PEACH, 12);
    opening_MotionLoad(ACTOR_PEACH, 13);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_PEACH, 14);
    opening_MotionLoad(ACTOR_PEACH, 15);
    HuPrcSleep(1);
    motions[0] = 2;
    motions[1] = opening_ActorTbl[ACTOR_YOSHI].motions[0].file;
    motions[2] = opening_ActorTbl[ACTOR_YOSHI].motions[1].file;
    opening_Actors[ACTOR_YOSHI] = opening_ObjCreate(info->file, (opening_ActorTbl + ACTOR_YOSHI)->flags, (opening_ActorTbl + ACTOR_YOSHI)->scale, (opening_ActorTbl + ACTOR_YOSHI)->shadowScale, motions);
    info++;
    HuVecCopyXYZ(&opening_Actors[ACTOR_YOSHI]->coords, 209.99998f, 0.0f, -150.0f);
    opening_ObjAngleSet(opening_Actors[ACTOR_YOSHI], 24.0f);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_YOSHI, 11);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_YOSHI, 12);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_YOSHI, 13);
    opening_MotionLoad(ACTOR_YOSHI, 14);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_YOSHI, 15);
    opening_MotionLoad(ACTOR_YOSHI, 16);
    motions[0] = 2;
    motions[1] = opening_ActorTbl[ACTOR_WARIO].motions[0].file;
    motions[2] = opening_ActorTbl[ACTOR_WARIO].motions[1].file;
    opening_Actors[ACTOR_WARIO] = opening_ObjCreate(info->file, (opening_ActorTbl + ACTOR_WARIO)->flags, (opening_ActorTbl + ACTOR_WARIO)->scale, (opening_ActorTbl + ACTOR_WARIO)->shadowScale, motions);
    HuVecCopyXYZ(&opening_Actors[ACTOR_WARIO]->coords, 40.0f, 0.0f, -40.0f);
    opening_ObjAngleSet(opening_Actors[ACTOR_WARIO], -43.0f);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_WARIO, 17);
    opening_MotionLoad(ACTOR_WARIO, 18);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_WARIO, 19);
    opening_MotionLoad(ACTOR_WARIO, 20);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_WARIO, 21);
    opening_MotionLoad(ACTOR_WARIO, 26);
    HuPrcSleep(1);
    info++;
    motions[0] = 2;
    motions[1] = opening_ActorTbl[ACTOR_DONKEY].motions[0].file;
    motions[2] = opening_ActorTbl[ACTOR_DONKEY].motions[1].file;
    opening_Actors[ACTOR_DONKEY] = opening_ObjCreate(info->file, (opening_ActorTbl + ACTOR_DONKEY)->flags, (opening_ActorTbl + ACTOR_DONKEY)->scale, (opening_ActorTbl + ACTOR_DONKEY)->shadowScale, motions);
    HuVecCopyXYZ(&opening_Actors[ACTOR_DONKEY]->coords, -40.0f, 0.0f, -170.0f);
    opening_ObjAngleSet(opening_Actors[ACTOR_DONKEY], 0.0f);
    opening_FaceCharSet(opening_Actors[ACTOR_DONKEY]->omObj1->model[0], ACTOR_DONKEY, 0);
    Hu3DModelDynamicFree(opening_Actors[ACTOR_DONKEY]->omObj1->model[0]);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_DONKEY, 8);
    opening_MotionLoad(ACTOR_DONKEY, 9);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_DONKEY, 10);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_DONKEY, 11);
    HuPrcSleep(1);
    opening_MotionLoad(ACTOR_DONKEY, 12);
    opening_MotionLoad(ACTOR_DONKEY, 13);
    HuPrcSleep(1);
    opening_MotionSet(ACTOR_MARIO, 8, 2);
    opening_MotionSet(ACTOR_LUIGI, 3, 2);
    opening_MotionSet(ACTOR_PEACH, 9, 2);
    opening_MotionSet(ACTOR_YOSHI, 7, 2);
    opening_MotionSet(ACTOR_WARIO, 13, 2);
    opening_MotionSet(ACTOR_DONKEY, 4, 2);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_KOOPA]->coords);
    pos.x -= 500.0f;
    pos.z += 1.0f;
    opening_ObjTurnStart(opening_Actors[ACTOR_KOOPA], pos.x, 0.0f, pos.z, 16.0f);
    HuPrcSleep(16);
    opening_SideCurtainOpen(60);
    opening_ObjWalkStart(opening_Actors[ACTOR_KOOPA], -350.0f, 0.0f, 160.0f, 40);
    opening_SpotFollow(&opening_Actors[ACTOR_KOOPA]->coords, 10);
    opening_SpotFollowFadeIn(&opening_Actors[ACTOR_KOOPA]->coords, 160, 30);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_KOOPA]->coords);
    pos.z += 4.0f;
    opening_ObjTurnStart(opening_Actors[ACTOR_KOOPA], pos.x, 0.0f, pos.z, 16.0f);
    HuPrcSleep(16);
    HuPrcSleep(14);
    Hu3DModelKill(opening_StageModels.sideCurtains);
    Hu3DModelKill(opening_StageModels.sideCurtainsOpenA);
    Hu3DModelKill(opening_StageModels.sideCurtainsOpenB);
    HuPrcSleep(3);
    HuPrcSleep(30);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 3, 8, 8, 2);
    // he shouts the warning
    opening_MesTimerMotion(1233, 150);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_MARIO]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_KOOPA], pos.x, 0.0f, pos.z, 16.0f);
    HuPrcSleep(16);
    opening_MotionShiftSet(ACTOR_KOOPA, 4, 8, 8, 2);
    HuPrcSleep(24);
    opening_MotionShiftSet(ACTOR_KOOPA, 5, 8, 8, 2);
    HuPrcSleep(36);
    opening_MotionShiftSet(ACTOR_MARIO, 12, 8, 8, 0);
    opening_MotionShiftSet(ACTOR_LUIGI, 10, 8, 8, 0);
    opening_MotionShiftSet(ACTOR_PEACH, 10, 8, 8, 0);
    opening_MotionShiftSet(ACTOR_YOSHI, 11, 8, 8, 0);
    opening_MotionShiftSet(ACTOR_WARIO, 17, 8, 8, 0);
    opening_MotionShiftSet(ACTOR_DONKEY, 8, 8, 8, 0);
    opening_FaceSet1(opening_Actors[ACTOR_LUIGI]->omObj1->model[0], 1, opening_LuigiFace);
    MBModelMotionWait(opening_Actors[ACTOR_MARIO]);
    opening_MotionShiftSet(ACTOR_MARIO, 13, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_LUIGI, 11, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_PEACH, 11, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_YOSHI, 12, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_WARIO, 18, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_DONKEY, 9, 8, 8, 2);
    HuPrcSleep(29);
    opening_MotionShiftSet(ACTOR_KOOPA, 6, 8, 8, 2);
    HuPrcSleep(15);
    HuPrcSleep(14);
    opening_MotionShiftSet(ACTOR_MARIO, 8, 0, 8, 2);
    opening_MotionShiftSet(ACTOR_LUIGI, 3, 0, 8, 2);
    opening_MotionShiftSet(ACTOR_PEACH, 9, 0, 8, 2);
    opening_MotionShiftSet(ACTOR_YOSHI, 7, 0, 8, 2);
    opening_MotionShiftSet(ACTOR_WARIO, 13, 0, 8, 2);
    opening_MotionShiftSet(ACTOR_DONKEY, 4, 0, 8, 2);
    opening_FaceCharSet(opening_Actors[ACTOR_LUIGI]->omObj1->model[0], ACTOR_LUIGI, 0);
    opening_FaceCharSet(opening_Actors[ACTOR_WARIO]->omObj1->model[0], ACTOR_WARIO, 0);
    HuPrcSleep(16);
    opening_MotionKill(ACTOR_KOOPA, 3);
    opening_MotionLoad(ACTOR_KOOPA, 7);
    opening_MotionLoad(ACTOR_KOOPA, 8);
    opening_MotionLoad(ACTOR_KOOPA, 9);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 3, 8, 8, 2);
    // nobody listens
    opening_MesTimerMotion(1234, 75);
    opening_MotionShiftSet(ACTOR_KOOPA, 7, 8, 8, 0);
    opening_FaceSet1(opening_Actors[ACTOR_KOOPA]->omObj1->model[0], 6, opening_KoopaFaceB);
    MBModelMotionWait(opening_Actors[ACTOR_KOOPA]);
    opening_MotionShiftSet(ACTOR_KOOPA, 8, 8, 8, 2);
    HuPrcSleep(75);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 0, 8, 15, 2);
    // Toad himself steps in
    opening_MesTimer(1235, 75);
    HuPrcSleep(15);
    for (i = 0; i < 30; i++) {
        ratio = 160.0f - ((30 - i) * 5.3333335f);
        opening_SpotColorSet(0, 0, 0, ratio);
        Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_TOAD]->coords, &screen);
        opening_SpotShow(0, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuPrcVSleep();
    }
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 0, 8, 8, 2);
    opening_MotionLoad(ACTOR_TOAD, 6);
    opening_MotionLoad(ACTOR_TOAD, 7);
    opening_MotionLoad(ACTOR_TOAD, 8);
    opening_MotionLoad(ACTOR_TOAD, 10);
    opening_MotionShiftSet(ACTOR_TOAD, 6, 8, 8, 0);
    MBModelMotionWait(opening_Actors[ACTOR_TOAD]);
    opening_MotionShiftSet(ACTOR_TOAD, 7, 8, 8, 2);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_TOAD]->coords);
    pos.x += -500.0f;
    opening_ObjTurnStart(opening_Actors[ACTOR_TOAD], pos.x, pos.y, pos.z, 8.0f);
    HuPrcSleep(8);
    opening_ObjWalkStart(opening_Actors[ACTOR_TOAD], 0.0f, 0.0f, 260.0f, 40);
    for (i = 0; i < 40; i++) {
        Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_TOAD]->coords, &screen);
        opening_SpotShow(0, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuPrcVSleep();
    }
    HuVecCopy3F(&pos, &gCameraList->pos);
    pos.x = -pos.x;
    pos.y = -pos.y;
    pos.z = -pos.z;
    opening_ObjTurnStart(opening_Actors[ACTOR_TOAD], pos.x, pos.y, pos.z, 8.0f);
    HuPrcSleep(8);
    opening_MotionShiftSet(ACTOR_TOAD, 10, 8, 8, 0);
    MBModelMotionWait(opening_Actors[ACTOR_TOAD]);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 0, 8, 8, 2);
    HuPrcSleep(16);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_TOAD]->coords);
    for (i = 0; i < 6; i++) {
        MBMotionShiftSet(opening_Actors[i], 1, 8, 16, 2);
        opening_ObjTurnStart(opening_Actors[i], pos.x, pos.y, pos.z, 16.0f);
    }
    opening_MotionShiftSet(ACTOR_KOOPA, 9, 8, 8, 0);
    opening_FaceSet1(opening_Actors[ACTOR_KOOPA]->omObj1->model[0], 6, opening_KoopaFaceA);
    HuPrcSleep(16);
    for (i = 0; i < 6; i++) {
        MBMotionShiftSet(opening_Actors[i], 0, 8, 8, 2);
    }
    MBModelMotionWait(opening_Actors[ACTOR_KOOPA]);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 1, 8, 8, 2);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_TOAD]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_KOOPA], pos.x, pos.y, pos.z, 8.0f);
    HuPrcSleep(8);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 0, 8, 8, 2);
    HuPrcSleep(8);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 1, 8, 8, 2);
    opening_ObjTurnStart(opening_Actors[ACTOR_TOAD], 0.0f, 0.0f, opening_Actors[ACTOR_TOAD]->coords.z + 1.0f, 8.0f);
    HuPrcSleep(8);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 3, 8, 8, 2);
    // the world shall have the name of the one who beats Bowser
    opening_MesTimerMotion(1236, 150);
    HuPrcSleep(150);
    opening_MotionKill(ACTOR_TOAD, 6);
    opening_MotionKill(ACTOR_TOAD, 10);
    opening_MotionShiftSet(ACTOR_TOAD, 7, 8, 8, 2);
    opening_ObjTurnStart(opening_Actors[ACTOR_TOAD], 350.0f, 0.0f, 209.99998f, 10.0f);
    HuPrcSleep(10);
    opening_ObjWalkStart(opening_Actors[ACTOR_TOAD], 350.0f, 0.0f, 209.99998f, 30);
    for (i = 0; i < 30; i++) {
        Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_TOAD]->coords, &screen);
        opening_SpotShow(0, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuPrcVSleep();
    }
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 1, 8, 8, 2);
    HuVecCopy3F(&pos, &gCameraList->pos);
    opening_ObjTurnStart(opening_Actors[ACTOR_TOAD], pos.x, pos.y, pos.z, 10.0f);
    HuPrcSleep(10);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 0, 8, 8, 2);
    HuVecCopy3F(&pos, &gCameraList->pos);
    MBMotionShiftSet(opening_Actors[ACTOR_MARIO], 1, 8, 8, 2);
    opening_ObjTurnStart(opening_Actors[ACTOR_MARIO], pos.x, pos.y, pos.z, 16.0f);
    HuPrcSleep(16);
    opening_ObjWalkStart(opening_Actors[ACTOR_MARIO], 130.0f, 0.0f, -40.0f, 20);
    MBMotionShiftSet(opening_Actors[ACTOR_LUIGI], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_PEACH], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_YOSHI], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_DONKEY], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_WARIO], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 1, 8, 8, 2);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_MARIO]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_LUIGI], pos.x, pos.y, pos.z, 10.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_PEACH], pos.x, pos.y, pos.z, 10.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_YOSHI], pos.x, pos.y, pos.z, 10.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_WARIO], pos.x, pos.y, pos.z, 10.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_DONKEY], pos.x, pos.y, pos.z, 10.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_KOOPA], pos.x, pos.y, pos.z, 10.0f);
    for (i = 0; i < 10; i++) {
        Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_MARIO]->coords, &screen);
        opening_SpotShow(0, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuPrcVSleep();
    }
    for (i = 0; i < 10; i++) {
        Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_MARIO]->coords, &screen);
        opening_SpotShow(0, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuVecCopy3F(&pos, &opening_Actors[ACTOR_MARIO]->coords);
        opening_ObjLookAt(opening_Actors[ACTOR_LUIGI], pos.x, pos.y, pos.z);
        opening_ObjLookAt(opening_Actors[ACTOR_PEACH], pos.x, pos.y, pos.z);
        opening_ObjLookAt(opening_Actors[ACTOR_YOSHI], pos.x, pos.y, pos.z);
        opening_ObjLookAt(opening_Actors[ACTOR_WARIO], pos.x, pos.y, pos.z);
        opening_ObjLookAt(opening_Actors[ACTOR_DONKEY], pos.x, pos.y, pos.z);
        opening_ObjLookAt(opening_Actors[ACTOR_KOOPA], pos.x, pos.y, pos.z);
        HuPrcVSleep();
    }
    MBMotionShiftSet(opening_Actors[ACTOR_LUIGI], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_PEACH], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_YOSHI], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_DONKEY], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_WARIO], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 0, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_MARIO, 15, 8, 8, 0);
    MBModelMotionWait(opening_Actors[ACTOR_MARIO]);
    opening_MotionShiftSet(ACTOR_MARIO, 16, 8, 8, 2);
    opening_FaceSet1(opening_Actors[ACTOR_MARIO]->omObj1->model[0], 0, opening_MarioFaceB);
    HuPrcSleep(10);
    HuVecCopy3F(&pos, &gCameraList->pos);
    MBMotionShiftSet(opening_Actors[ACTOR_LUIGI], 1, 8, 8, 2);
    opening_ObjTurnStart(opening_Actors[ACTOR_LUIGI], pos.x, pos.y, pos.z, 16.0f);
    HuPrcSleep(16);
    opening_ObjWalkStart(opening_Actors[ACTOR_LUIGI], 209.99998f, 0.0f, -40.0f, 20);
    MBMotionShiftSet(opening_Actors[ACTOR_PEACH], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_YOSHI], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_DONKEY], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_WARIO], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 1, 8, 8, 2);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_LUIGI]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_PEACH], pos.x, pos.y, pos.z, 10.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_YOSHI], pos.x, pos.y, pos.z, 10.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_WARIO], pos.x, pos.y, pos.z, 10.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_DONKEY], pos.x, pos.y, pos.z, 10.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_KOOPA], pos.x, pos.y, pos.z, 10.0f);
    for (i = 0; i < 10; i++) {
        Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_LUIGI]->coords, &screen);
        opening_SpotShow(1, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuPrcVSleep();
    }
    for (i = 0; i < 10; i++) {
        Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_LUIGI]->coords, &screen);
        opening_SpotShow(1, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuVecCopy3F(&pos, &opening_Actors[ACTOR_LUIGI]->coords);
        opening_ObjLookAt(opening_Actors[ACTOR_PEACH], pos.x, pos.y, pos.z);
        opening_ObjLookAt(opening_Actors[ACTOR_YOSHI], pos.x, pos.y, pos.z);
        opening_ObjLookAt(opening_Actors[ACTOR_WARIO], pos.x, pos.y, pos.z);
        opening_ObjLookAt(opening_Actors[ACTOR_DONKEY], pos.x, pos.y, pos.z);
        opening_ObjLookAt(opening_Actors[ACTOR_KOOPA], pos.x, pos.y, pos.z);
        HuPrcVSleep();
    }
    MBMotionShiftSet(opening_Actors[ACTOR_PEACH], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_YOSHI], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_DONKEY], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_WARIO], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 0, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_LUIGI, 13, 8, 8, 0);
    MBModelMotionWait(opening_Actors[ACTOR_LUIGI]);
    opening_MotionShiftSet(ACTOR_LUIGI, 14, 8, 8, 2);
    HuPrcSleep(10);
    HuVecCopy3F(&pos, &gCameraList->pos);
    MBMotionShiftSet(opening_Actors[ACTOR_PEACH], 1, 8, 8, 2);
    opening_ObjTurnStart(opening_Actors[ACTOR_PEACH], pos.x, pos.y, pos.z, 16.0f);
    HuPrcSleep(16);
    opening_ObjWalkStart(opening_Actors[ACTOR_PEACH], -260.0f, 0.0f, -40.0f, 20);
    MBMotionShiftSet(opening_Actors[ACTOR_YOSHI], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_DONKEY], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_WARIO], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 1, 8, 8, 2);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_PEACH]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_YOSHI], pos.x, pos.y, pos.z, 10.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_WARIO], gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z, 5.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_DONKEY], gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z, 5.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_KOOPA], pos.x, pos.y, pos.z, 10.0f);
    for (i = 0; i < 5; i++) {
        Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_PEACH]->coords, &screen);
        opening_SpotShow(2, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuPrcVSleep();
    }
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_PEACH]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_WARIO], pos.x, pos.y, pos.z, 5.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_DONKEY], pos.x, pos.y, pos.z, 5.0f);
    for (; i < 10; i++) {
        Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_PEACH]->coords, &screen);
        opening_SpotShow(2, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuPrcVSleep();
    }
    for (i = 0; i < 10; i++) {
        Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_PEACH]->coords, &screen);
        opening_SpotShow(2, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuVecCopy3F(&pos, &opening_Actors[ACTOR_PEACH]->coords);
        opening_ObjLookAt(opening_Actors[ACTOR_YOSHI], pos.x, pos.y, pos.z);
        opening_ObjLookAt(opening_Actors[ACTOR_WARIO], pos.x, pos.y, pos.z);
        opening_ObjLookAt(opening_Actors[ACTOR_DONKEY], pos.x, pos.y, pos.z);
        opening_ObjLookAt(opening_Actors[ACTOR_KOOPA], pos.x, pos.y, pos.z);
        HuPrcVSleep();
    }
    MBMotionShiftSet(opening_Actors[ACTOR_YOSHI], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_DONKEY], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_WARIO], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 0, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_PEACH, 13, 8, 8, 0);
    opening_FaceSet1(opening_Actors[ACTOR_PEACH]->omObj1->model[0], 2, opening_PeachFaceD);
    opening_FaceCharSet(opening_Actors[ACTOR_PEACH]->omObj1->model[0], ACTOR_PEACH, 0);
    MBModelMotionWait(opening_Actors[ACTOR_PEACH]);
    opening_MotionShiftSet(ACTOR_PEACH, 14, 8, 8, 2);
    HuPrcSleep(10);
    HuVecCopy3F(&pos, &gCameraList->pos);
    MBMotionShiftSet(opening_Actors[ACTOR_YOSHI], 1, 8, 8, 2);
    opening_ObjTurnStart(opening_Actors[ACTOR_YOSHI], pos.x, pos.y, pos.z, 16.0f);
    HuPrcSleep(16);
    opening_ObjWalkStart(opening_Actors[ACTOR_YOSHI], 290.0f, 0.0f, -40.0f, 20);
    MBMotionShiftSet(opening_Actors[ACTOR_DONKEY], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_WARIO], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 1, 8, 8, 2);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_YOSHI]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_WARIO], gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z, 5.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_DONKEY], pos.x, pos.y, pos.z, 10.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_KOOPA], pos.x, pos.y, pos.z, 10.0f);
    for (i = 0; i < 5; i++) {
        Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_YOSHI]->coords, &screen);
        opening_SpotShow(3, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuPrcVSleep();
    }
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_YOSHI]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_WARIO], pos.x, pos.y, pos.z, 5.0f);
    for (; i < 10; i++) {
        Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_YOSHI]->coords, &screen);
        opening_SpotShow(3, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuPrcVSleep();
    }
    for (i = 0; i < 10; i++) {
        Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_YOSHI]->coords, &screen);
        opening_SpotShow(3, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuVecCopy3F(&pos, &opening_Actors[ACTOR_YOSHI]->coords);
        opening_ObjLookAt(opening_Actors[ACTOR_WARIO], pos.x, pos.y, pos.z);
        opening_ObjLookAt(opening_Actors[ACTOR_DONKEY], pos.x, pos.y, pos.z);
        opening_ObjLookAt(opening_Actors[ACTOR_KOOPA], pos.x, pos.y, pos.z);
        HuPrcVSleep();
    }
    MBMotionShiftSet(opening_Actors[ACTOR_DONKEY], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_WARIO], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 0, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_YOSHI, 14, 8, 8, 0);
    MBModelMotionWait(opening_Actors[ACTOR_YOSHI]);
    opening_MotionShiftSet(ACTOR_YOSHI, 15, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_WARIO], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_DONKEY], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 1, 8, 8, 2);
    opening_ObjTurnStart(opening_Actors[ACTOR_WARIO], pos.x, pos.y, pos.z, 10.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_DONKEY], pos.x, pos.y, pos.z, 10.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_KOOPA], pos.x, pos.y, pos.z, 10.0f);
    HuPrcSleep(10);
    MBMotionShiftSet(opening_Actors[ACTOR_WARIO], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_DONKEY], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 0, 8, 8, 2);
    HuVecCopy3F(&pos, &gCameraList->pos);
    MBMotionShiftSet(opening_Actors[ACTOR_WARIO], 1, 8, 8, 2);
    opening_ObjTurnStart(opening_Actors[ACTOR_WARIO], pos.x, pos.y, pos.z, 16.0f);
    HuPrcSleep(16);
    opening_ObjWalkStart(opening_Actors[ACTOR_WARIO], 0.0f, 0.0f, -40.0f, 20);
    MBMotionShiftSet(opening_Actors[ACTOR_DONKEY], 1, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 1, 8, 8, 2);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_WARIO]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_DONKEY], pos.x, pos.y, pos.z, 10.0f);
    opening_ObjTurnStart(opening_Actors[ACTOR_KOOPA], pos.x, pos.y, pos.z, 10.0f);
    for (i = 0; i < 10; i++) {
        Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_WARIO]->coords, &screen);
        opening_SpotShow(4, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuPrcVSleep();
    }
    for (i = 0; i < 10; i++) {
        Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_WARIO]->coords, &screen);
        opening_SpotShow(4, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuVecCopy3F(&pos, &opening_Actors[ACTOR_WARIO]->coords);
        opening_ObjLookAt(opening_Actors[ACTOR_DONKEY], pos.x, pos.y, pos.z);
        opening_ObjLookAt(opening_Actors[ACTOR_KOOPA], pos.x, pos.y, pos.z);
        HuPrcVSleep();
    }
    MBMotionShiftSet(opening_Actors[ACTOR_DONKEY], 0, 8, 8, 2);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 0, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_WARIO, 20, 8, 8, 0);
    MBModelMotionWait(opening_Actors[ACTOR_WARIO]);
    opening_MotionShiftSet(ACTOR_WARIO, 21, 8, 8, 2);
    opening_FaceCharSet(opening_Actors[ACTOR_WARIO]->omObj1->model[0], ACTOR_WARIO, 0);
    HuPrcSleep(10);
    HuVecCopy3F(&pos, &gCameraList->pos);
    MBMotionShiftSet(opening_Actors[ACTOR_DONKEY], 1, 8, 8, 2);
    opening_ObjTurnStart(opening_Actors[ACTOR_DONKEY], pos.x, pos.y, pos.z, 16.0f);
    HuPrcSleep(16);
    opening_ObjWalkStart(opening_Actors[ACTOR_DONKEY], -140.0f, 0.0f, -40.0f, 20);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 1, 8, 8, 2);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_DONKEY]->coords);
    opening_ObjTurnStart(opening_Actors[ACTOR_KOOPA], pos.x, pos.y, pos.z, 10.0f);
    for (i = 0; i < 10; i++) {
        Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_DONKEY]->coords, &screen);
        opening_SpotShow(5, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuPrcVSleep();
    }
    for (i = 0; i < 10; i++) {
        Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_DONKEY]->coords, &screen);
        opening_SpotShow(5, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuVecCopy3F(&pos, &opening_Actors[ACTOR_DONKEY]->coords);
        opening_ObjLookAt(opening_Actors[ACTOR_KOOPA], pos.x, pos.y, pos.z);
        HuPrcVSleep();
    }
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 0, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_DONKEY, 11, 8, 8, 0);
    MBModelMotionWait(opening_Actors[ACTOR_DONKEY]);
    opening_MotionShiftSet(ACTOR_DONKEY, 12, 8, 8, 2);
    HuPrcSleep(10);
    HuPrcSleep(3);
    // all agree
    opening_MesExec(1237, 0, 1);
    HuPrcSleep(40);
    for (i = 0; i < 6; i++) {
        MBMotionShiftSet(opening_Actors[i], 1, 8, 8, 2);
        HuVecCopy3F(&pos, &opening_Actors[i]->coords);
        pos.x += -500.0f;
        opening_ObjTurnStart(opening_Actors[i], pos.x, pos.y, pos.z, 8.0f);
    }
    HuPrcSleep(16);
    opening_MotionShiftSet(ACTOR_MARIO, 17, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_LUIGI, 15, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_PEACH, 15, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_YOSHI, 16, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_WARIO, 26, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_DONKEY, 13, 8, 8, 2);
    for (i = 0; i < 6; i++) {
        HuVecCopy3F(&pos, &opening_Actors[i]->coords);
        pos.x += -900.0f;
        opening_ObjWalkStart(opening_Actors[i], pos.x, pos.y, pos.z, 90);
    }
    opening_MesClose();
    opening_SpotFadeIn(160, 30);
    opening_SpotColorSet(0, 0, 0, 0);
    for (i = 0; i < 8; i++) {
        opening_SpotHide(i);
    }
    // they run off
    opening_MesTimerMotion(1238, 90);
    HuPrcSleep(30);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 1, 8, 8, 2);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_KOOPA]->coords);
    pos.x += -500.0f;
    opening_ObjTurnStart(opening_Actors[ACTOR_KOOPA], pos.x, pos.y, pos.z, 8.0f);
    MBMotionShiftSet(opening_Actors[ACTOR_KOOPA], 2, 8, 8, 2);
    HuVecCopy3F(&pos, &opening_Actors[ACTOR_KOOPA]->coords);
    pos.x += -400.0f;
    opening_ObjWalkStart(opening_Actors[ACTOR_KOOPA], pos.x, pos.y, pos.z, 40);
    HuPrcSleep(60);
    stage = &opening_StageTbl[5];
    opening_StageModels.curtain = opening_StageModelCreate(stage->file, 0.0f, 0.0f, 0.0f, 1.0f, 0x6A9);
    stage++;
    opening_StageModels.curtainOpen = opening_StageModelCreate(stage->file, 0.0f, 0.0f, 0.0f, 1.0f, 0x6AD);
    opening_CurtainClose(180);
    opening_SpotFollowFadeOut(&opening_Actors[ACTOR_TOAD]->coords, 160, 15);
    HuPrcSleep(15);
    opening_MotionShiftSet(ACTOR_TOAD, 7, 8, 8, 2);
    opening_ObjTurnStart(opening_Actors[ACTOR_TOAD], 0.0f, 0.0f, opening_Actors[ACTOR_TOAD]->coords.z, 8.0f);
    HuPrcSleep(8);
    opening_ObjWalkStart(opening_Actors[ACTOR_TOAD], 0.0f, 0.0f, opening_Actors[ACTOR_TOAD]->coords.z, 30);
    opening_SpotFollow(&opening_Actors[ACTOR_TOAD]->coords, 22);
    // the curtain falls
    opening_MesTimer(1239, 90);
    opening_SpotFollow(&opening_Actors[ACTOR_TOAD]->coords, 8);
    HuVecCopy3F(&pos, &gCameraList->pos);
    opening_ObjTurnStart(opening_Actors[ACTOR_TOAD], pos.x, pos.y, pos.z, 8.0f);
    HuPrcSleep(8);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 0, 8, 8, 2);
    for (i = 0; i < 6; i++) {
        MBModelKill(opening_Actors[i]);
    }
    opening_MotionKill(ACTOR_MARIO, 8);
    opening_MotionKill(ACTOR_MARIO, 12);
    opening_MotionKill(ACTOR_MARIO, 13);
    opening_MotionKill(ACTOR_MARIO, 14);
    opening_MotionKill(ACTOR_MARIO, 15);
    opening_MotionKill(ACTOR_MARIO, 16);
    opening_MotionKill(ACTOR_MARIO, 17);
    opening_MotionKill(ACTOR_LUIGI, 3);
    opening_MotionKill(ACTOR_LUIGI, 10);
    opening_MotionKill(ACTOR_LUIGI, 11);
    opening_MotionKill(ACTOR_LUIGI, 12);
    opening_MotionKill(ACTOR_LUIGI, 13);
    opening_MotionKill(ACTOR_LUIGI, 14);
    opening_MotionKill(ACTOR_LUIGI, 15);
    opening_MotionKill(ACTOR_PEACH, 9);
    opening_MotionKill(ACTOR_PEACH, 10);
    opening_MotionKill(ACTOR_PEACH, 11);
    opening_MotionKill(ACTOR_PEACH, 12);
    opening_MotionKill(ACTOR_PEACH, 13);
    opening_MotionKill(ACTOR_PEACH, 14);
    opening_MotionKill(ACTOR_PEACH, 15);
    opening_MotionKill(ACTOR_YOSHI, 7);
    opening_MotionKill(ACTOR_YOSHI, 11);
    opening_MotionKill(ACTOR_YOSHI, 12);
    opening_MotionKill(ACTOR_YOSHI, 13);
    opening_MotionKill(ACTOR_YOSHI, 14);
    opening_MotionKill(ACTOR_YOSHI, 15);
    opening_MotionKill(ACTOR_YOSHI, 16);
    opening_MotionKill(ACTOR_WARIO, 13);
    opening_MotionKill(ACTOR_WARIO, 17);
    opening_MotionKill(ACTOR_WARIO, 18);
    opening_MotionKill(ACTOR_WARIO, 19);
    opening_MotionKill(ACTOR_WARIO, 20);
    opening_MotionKill(ACTOR_WARIO, 21);
    opening_MotionKill(ACTOR_WARIO, 26);
    opening_MotionKill(ACTOR_DONKEY, 4);
    opening_MotionKill(ACTOR_DONKEY, 8);
    opening_MotionKill(ACTOR_DONKEY, 9);
    opening_MotionKill(ACTOR_DONKEY, 10);
    opening_MotionKill(ACTOR_DONKEY, 11);
    opening_MotionKill(ACTOR_DONKEY, 12);
    opening_MotionKill(ACTOR_DONKEY, 13);
    opening_MotionKill(ACTOR_KOOPA, 4);
    opening_MotionKill(ACTOR_KOOPA, 5);
    opening_MotionKill(ACTOR_KOOPA, 6);
    MBModelKill(opening_Actors[ACTOR_KOOPA]);
    HuPrcSleep(20);
    opening_FXPlay(207);
    HuPrcSleep(67);
    HuPrcSleep(30);
    opening_MotionShiftSet(ACTOR_TOAD, 8, 8, 8, 2);
    // Toad ends the story
    opening_MesExec(1240, 0, 1);
    HuPrcSleep(90);
    opening_MesClose();
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 2, 8, 8, 0);
    MBModelMotionWait(opening_Actors[ACTOR_TOAD]);
    MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 0, 8, 8, 2);
    opening_MotionShiftSet(ACTOR_TOAD, 7, 8, 8, 2);
    HuVecCopyXYZ(&pos, 900.0f, 0.0f, 209.99998f);
    opening_ObjTurnStart(opening_Actors[ACTOR_TOAD], pos.x, pos.y, pos.z, 8.0f);
    HuPrcSleep(8);
    opening_ObjWalkStart(opening_Actors[ACTOR_TOAD], pos.x, pos.y, pos.z, 90);
    opening_SpotFollow(&opening_Actors[ACTOR_TOAD]->coords, 60);
    opening_SpotFollowFadeIn(&opening_Actors[ACTOR_TOAD]->coords, 160, 30);
    opening_SpotFree();
    opening_MotionKill(ACTOR_TOAD, 7);
    opening_MotionKill(ACTOR_TOAD, 8);
    MBModelKill(opening_Actors[ACTOR_TOAD]);
    opening_FaceAnimKill1(0);
    opening_FaceAnimKill1(1);
    opening_FaceAnimKill1(2);
    opening_FaceAnimKill1(3);
    opening_FaceAnimKill1(4);
    opening_FaceAnimKill1(5);
    opening_FaceAnimKill1(8);
    opening_FaceAnimKill1(6);
    HuPrcSleep(3);
    Hu3DMotionCopy(opening_StageModels.curtain, opening_StageModels.curtain);
    Hu3DModelKill(opening_StageModels.curtainOpen);
    opening_SpriteKill(&opening_Sprites[0]);
    HuPrcSleep(3);
    MBBackLoad(63);
    MBBackScaleProcKill();
    HuPrcSleep(3);
    opening_SpriteCreate(0xE0014, 159, 169, &opening_Sprites[2]);
    HuPrcSleep(3);
    opening_StageModels.curtainOpen = opening_StageModelCreate(opening_StageTbl[6].file, 0.0f, 0.0f, 0.0f, 1.0f, 0x6AD);
    opening_CurtainOpen(180);
    HuPrcSleep(90);
    for (i = 0; i < 90; i++) {
        opening_CameraPos.z -= 40.0f;
        opening_CameraAt.z -= 40.0f;
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    Hu3DModelKill(opening_StageModels.curtain);
    i = TRUE;
    Hu3DModelKill(opening_StageModels.curtainOpen);
    Hu3DModelKill(opening_StageModels.stage);
    Hu3DModelKill(opening_StageModels.lift);
    alpha = 0;
    opening_StateSet(4);
    HuPrcSleep(3);
    HuAudFXStopAll();
    opening_TitlePicInit();
    HuPrcSleep(10);
    MBBackKill();
    MBBackLoad(62);
    MBBackScaleProcKill();
    opening_TitlePicOpen();
    HuPrcSleep(3);
    opening_SpriteShow(&opening_Sprites[2]);
    opening_SpritePriSet(&opening_Sprites[2], 15);
    opening_SpriteAttrClear(&opening_Sprites[2]);
    opening_SpriteAttrSet(&opening_Sprites[2], 0x1008);
    if (opening_PadIsInserted()) {
        while (TRUE) {
            if (i) {
                alpha += 24;
                if (alpha >= 736) {
                    alpha = 255;
                    i = FALSE;
                }
            } else {
                alpha -= 24;
                if (alpha < 50) {
                    alpha = 50;
                    i = TRUE;
                }
            }
            shownAlpha = CLAMP_ALPHA(alpha);
            opening_SpriteTPLvlSet(&opening_Sprites[2], shownAlpha);
            if (HuSndMusStateGet(opening_MusicNo) == 0) {
                break;
            }
            HuPrcVSleep();
        }
        opening_SpriteTPLvlSet(&opening_Sprites[2], 255);
    } else {
        while (HuSndMusStateGet(opening_MusicNo) != 0) {
            HuPrcVSleep();
        }
    }
}

// Creates the task of the title screen.
Process *opening_TitleProcCreate(void) {
    return omAddPrcObj(opening_TitleProc, 0x5000, 0x2000, 0);
}

// Runs the title screen, then ends.
void opening_TitleProc(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        opening_Sprites[i].active = FALSE;
    }
    Hu3DBGColorSet(0, 0, 0);
    Hu3DBackClearSet(1);
    opening_CameraTask = opening_CameraCreate();
    opening_TitleExec();
    HuPrcSleep(3);
    opening_End();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Clears the flag that START is allowed.
void opening_TitleStartClear(void) {
    opening_TitleStartF = FALSE;
}

// Is START allowed.
s32 opening_TitleStartGet(void) {
    return opening_TitleStartF;
}

// The title screen.
void opening_TitleExec(void) {
    s32 alpha;
    s32 shownAlpha;
    s32 fadeIn;
    s32 i;

    opening_TitlePicInit();
    HuPrcSleep(3);
    MBBackLoad(0x3E);
    MBBackScaleProcKill();
    opening_TitlePicOpen();
    HuPrcSleep(3);
    for (i = 0; i < 54; i++) {
        HuPrcVSleep();
    }
    opening_TitleStartF = 1;
    if (opening_PadIsInserted()) {
        opening_SpriteCreate(0xE0014, 0x9F, 0xA9, &opening_Sprites[2]);
        opening_SpriteShow(&opening_Sprites[2]);
        alpha = 0;
        opening_SpritePriSet(&opening_Sprites[2], 15);
        opening_SpriteAttrClear(&opening_Sprites[2]);
        fadeIn = TRUE;
        opening_SpriteAttrSet(&opening_Sprites[2], 0x1008);
        opening_SpriteShow(&opening_Sprites[2]);
        while (TRUE) {
            if (fadeIn) {
                alpha += 24;
                if (alpha >= 736) {
                    alpha = 255;
                    fadeIn = FALSE;
                }
            } else {
                alpha -= 24;
                if (alpha < 50) {
                    alpha = 50;
                    fadeIn = TRUE;
                }
            }
            shownAlpha = CLAMP_ALPHA(alpha);
            opening_SpriteTPLvlSet(&opening_Sprites[2], shownAlpha);
            if (HuSndMusStateGet(opening_MusicNo) == 0) {
                break;
            }
            HuPrcVSleep();
        }
    } else {
        opening_SpriteCreate(0xE0017, 0xA0, 0xA1, &opening_Sprites[2]);
        opening_SpriteShow(&opening_Sprites[2]);
        opening_SpriteAttrClear(&opening_Sprites[2]);
        opening_SpriteAttrSet(&opening_Sprites[2], 8);
        SprPrioSet(opening_Sprites[2].group, 0, 0x26AC);
        while (HuSndMusStateGet(opening_MusicNo) != 0) {
            HuPrcVSleep();
        }
    }
    opening_SpriteHide(&opening_Sprites[2]);
    opening_SpriteTPLvlSet(&opening_Sprites[2], 255);
}

// Opens the hole in the cover to a size.
void opening_WipePicMaskSet(s32 centerX, s32 centerY, f32 scale) {
    ColorRGBA *pixels = opening_WipePicWork;
    u8 *mask = opening_WipePicMask;
    f32 ratio = 1.0f / scale;
    s32 x;
    s32 y;
    s32 u;
    s32 v;

    for (x = 0; x < 262; x++) {
        for (y = 0; y < 82; y++) {
            u = (x - centerX) * ratio + 32.0f;
            v = (y - centerY) * ratio + 32.0f;
            if (u >= 0 && u < 64 && v >= 0 && v < 64) {
                pixels[x + y * 262].a = mask[u + v * 64];
            }
        }
    }
}

// Loads the pictures over the logo of the title.
void opening_TitlePicInit(void) {
    opening_WipePicLoad();
    opening_SpriteCreate(0xE001C, 0xA0, 0xCA, &opening_Sprites[0]);
    opening_SpriteAttrClear(&opening_Sprites[0]);
    opening_SpriteHide(&opening_Sprites[0]);
}

// Opens the cover from the middle, then fades the rest of it.
void opening_TitlePicOpen(void) {
    ColorRGBA *pixel;
    s32 i;

    opening_WipePicStart();
    opening_SpriteShow(&opening_Sprites[0]);
    opening_SpriteAttrSet(&opening_Sprites[0], 0x1008);
    opening_SpriteTPLvlSet(&opening_Sprites[0], 255);
    HuPrcSleep(30);
    for (i = 0; i < 20; i++) {
        opening_WipePicMaskSet(131, 41, i * 0.025f * 9.0f + 0.1f);
        HuPrcVSleep();
    }
    pixel = opening_WipePicWork;
    for (i = 0; i < 262 * 82; i++) {
        pixel->a = 0;
        pixel++;
    }
    opening_MusicNo = opening_MusicPlay(2);
    HuPrcSleep(16);
    for (i = 0; i < 31; i++) {
        opening_SpriteTPLvlSet(&opening_Sprites[0], 255.0f - i * 0.033333335f * 255.0f);
        HuPrcVSleep();
    }
    opening_SpriteTPLvlSet(&opening_Sprites[0], 0);
    HuPrcSleep(3);
    opening_SpriteKill(&opening_Sprites[0]);
}

// The screen gets dark.
void opening_SpotFadeOut(u16 alpha, s32 frames) {
    s32 i;

    for (i = 0; i <= frames; i++) {
        opening_SpotColorSet(0, 0, 0, alpha / frames * (f32) i);
        HuPrcVSleep();
    }
}

// The screen gets bright.
void opening_SpotFadeIn(u16 alpha, s32 frames) {
    f32 ratio;
    s32 i;

    for (i = 0; i <= frames; i++) {
        ratio = 1.0f - (f32) i / frames;
        opening_SpotColorSet(0, 0, 0, alpha * ratio);
        HuPrcVSleep();
    }
}

// Gets dark around a figure.
void opening_SpotFollowFadeOut(Vec *pos, u16 alpha, s32 frames) {
    Vec2f screen;
    f32 ratio;
    s32 i;

    for (i = 1; i <= frames; i++) {
        ratio = (f32) i / frames;
        opening_SpotColorSet(0, 0, 0, alpha * ratio);
        Hu3DCam3DToScreen(0, pos, &screen);
        opening_SpotShow(0, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuPrcVSleep();
    }
}

// Gets bright around a figure.
void opening_SpotFollowFadeIn(Vec *pos, u16 alpha, s32 frames) {
    Vec2f screen;
    f32 ratio;
    s32 i;

    for (i = 1; i <= frames; i++) {
        ratio = 1.0f - (f32) i / frames;
        opening_SpotColorSet(0, 0, 0, alpha * ratio);
        Hu3DCam3DToScreen(0, pos, &screen);
        opening_SpotShow(0, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuPrcVSleep();
    }
}

// Keeps the spotlight on a figure.
void opening_SpotFollow(Vec *pos, s32 frames) {
    Vec2f screen;
    s32 i;

    for (i = 1; i <= frames; i++) {
        Hu3DCam3DToScreen(0, pos, &screen);
        opening_SpotShow(0, screen.x / 2.0f, screen.y / 2.0f, NULL);
        HuPrcVSleep();
    }
}

// Sets the camera.
void opening_CameraSet(void) {
    Vec pos;
    Vec at;
    Vec up;

    HuVecCopy3F(&pos, &opening_CameraPos);
    HuVecCopy3F(&at, &opening_CameraAt);
    HuVecCopy3F(&up, &opening_CameraUp);
    Hu3DCamSetPerspective(0, 17.0f, 500.0f, 6000.0f);
    Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
    Hu3DCamUpdateMtx(0);
}

// Sets the camera each frame.
void opening_CameraProc(void) {
    while (TRUE) {
        opening_CameraSet();
        HuPrcVSleep();
    }
}

// Creates the task of the camera.
Process *opening_CameraCreate(void) {
    opening_CameraSet();
    return omAddPrcObj(opening_CameraProc, 0x1001, 0, 0);
}

// Empty function.
void opening_CameraNop(void) {
}

// Holds the curtain some frames for all picture buffers.
void opening_CurtainEnd(omObjData *obj) {
    obj->rot.y += 1.0f;
    opening_VtxBlendSet(&opening_CurtainBlend, obj->rot.z);
    if (obj->rot.y > 3.0f) {
        omDelObj(obj);
    }
}

// Raises the curtain.
void opening_CurtainOpenMain(omObjData *obj) {
    f32 time = obj->rot.y;
    f32 length = obj->rot.z;
    f32 ratio;

    if (time >= length) {
        opening_VtxBlendSet(&opening_CurtainBlend, 0.0f);
        obj->func = opening_CurtainEnd;
        obj->rot.y = 0.0f;
        obj->rot.z = 0.0f;
    } else {
        ratio = 1.0f - time / length;
        if (ratio < 0.0f) {
            ratio = 0.0f;
        }
        opening_VtxBlendSet(&opening_CurtainBlend, ratio);
        obj->rot.y += 1.0f;
    }
}

// Starts that.
void opening_CurtainOpen(s32 frames) {
    omObjData *obj;

    opening_VtxBlendInit(&opening_CurtainBlend, opening_StageModels.curtain, "C161_000-donchou", opening_StageModels.curtainOpen, "C161_000-donchou2");
    obj = omAddObj(6, 0, 0, -1, opening_CurtainOpenMain);
    obj->rot.x = obj->rot.y = 0.0f;
    obj->rot.z = frames;
}

// Lowers the curtain.
void opening_CurtainCloseMain(omObjData *obj) {
    f32 time = obj->rot.y;
    f32 ratio;

    if (time >= obj->rot.z) {
        opening_VtxBlendSet(&opening_CurtainBlend, 1.0f);
        obj->func = opening_CurtainEnd;
        obj->rot.y = 0.0f;
        obj->rot.z = 1.0f;
    } else {
        ratio = time / obj->rot.z;
        if (ratio > 1.0f) {
            ratio = 1.0f;
        }
        opening_VtxBlendSet(&opening_CurtainBlend, ratio);
        obj->rot.y += 1.0f;
    }
}

// Starts that.
void opening_CurtainClose(s32 frames) {
    omObjData *obj;

    opening_VtxBlendInit(&opening_CurtainBlend, opening_StageModels.curtain, "C161_000-donchou", opening_StageModels.curtainOpen, "C161_000-donchou2");
    obj = omAddObj(6, 0, 0, -1, opening_CurtainCloseMain);
    obj->rot.x = obj->rot.y = 0.0f;
    obj->rot.z = frames;
}

// The same for the side curtains.
void opening_SideCurtainEnd(omObjData *obj) {
    obj->rot.y += 1.0f;
    opening_VtxBlendSet(&opening_SideCurtainBlendR, obj->rot.z);
    opening_VtxBlendSet(&opening_SideCurtainBlendL, obj->rot.z);
    if (obj->rot.y > 6.0f) {
        omDelObj(obj);
    }
}

// Opens the side curtains.
void opening_SideCurtainOpenMain(omObjData *obj) {
    f32 time = obj->rot.y;
    f32 length = obj->rot.z;
    f32 ratio;

    if (time > length) {
        opening_VtxBlendSet(&opening_SideCurtainBlendR, 0.0f);
        opening_VtxBlendSet(&opening_SideCurtainBlendL, 0.0f);
        obj->func = opening_SideCurtainEnd;
        obj->rot.y = 0.0f;
        obj->rot.z = 0.0f;
    } else {
        ratio = 1.0f - time / length;
        if (ratio < 0.0f) {
            ratio = 0.0f;
        }
        opening_VtxBlendSet(&opening_SideCurtainBlendR, ratio);
        opening_VtxBlendSet(&opening_SideCurtainBlendL, ratio);
        obj->rot.y += 1.0f;
    }
}

// Starts that.
void opening_SideCurtainOpen(s32 frames) {
    omObjData *obj;

    opening_VtxBlendInit(&opening_SideCurtainBlendR, opening_StageModels.sideCurtains, "okstage1-right_c", opening_StageModels.sideCurtainsOpenB, "okstage2-right_c");
    opening_VtxBlendInit(&opening_SideCurtainBlendL, opening_StageModels.sideCurtains, "okstage1-light_c1", opening_StageModels.sideCurtainsOpenB, "okstage2-light_c1");
    obj = omAddObj(6, 0, 0, -1, opening_SideCurtainOpenMain);
    obj->rot.x = obj->rot.y = 0.0f;
    obj->rot.z = frames;
}

// Closes the side curtains.
void opening_SideCurtainCloseMain(omObjData *obj) {
    f32 ratio;

    if (obj->rot.y > obj->rot.z) {
        opening_VtxBlendSet(&opening_SideCurtainBlendR, 1.0f);
        opening_VtxBlendSet(&opening_SideCurtainBlendL, 1.0f);
        obj->func = opening_SideCurtainEnd;
        obj->rot.y = 0.0f;
        obj->rot.z = 1.0f;
    } else {
        ratio = obj->rot.y / obj->rot.z;
        if (ratio > 1.0f) {
            ratio = 1.0f;
        }
        opening_VtxBlendSet(&opening_SideCurtainBlendR, ratio);
        opening_VtxBlendSet(&opening_SideCurtainBlendL, ratio);
        obj->rot.y += 1.0f;
    }
}

// Starts that.
void opening_SideCurtainClose(s32 frames) {
    omObjData *obj;

    opening_VtxBlendInit(&opening_SideCurtainBlendR, opening_StageModels.sideCurtains, "okstage1-right_c", opening_StageModels.sideCurtainsOpenA, "okstage-right_c");
    opening_VtxBlendInit(&opening_SideCurtainBlendL, opening_StageModels.sideCurtains, "okstage1-light_c1", opening_StageModels.sideCurtainsOpenA, "okstage-light_c1");
    obj = omAddObj(6, 0, 0, -1, opening_SideCurtainCloseMain);
    obj->rot.x = obj->rot.y = 0.0f;
    obj->rot.z = frames;
}

// The two carriers let go of the sign of Mario and fly away.
void opening_MarioSignLeaveMain(omObjData *obj) {
    Vec from;
    Vec to;
    Vec pos;
    Vec diff;
    f32 angle;
    f32 time;
    f32 ratio;
    f32 bob;

    HuVecCopyXYZ(&to, obj->trans.x, obj->trans.y, obj->trans.z);
    HuVecCopy3F(&from, &to);
    from.y += 200.0f;
    from.z += 800.0f;
    angle = obj->rot.x;
    time = obj->rot.y;
    ratio = time * 0.033333335f;
    angle += 7.0f;
    if (angle > 360.0f) {
        angle -= 360.0f;
    }
    bob = sindf(angle) * 20.0f;
    HuVecSubtract(&diff, &to, &from);
    pos.x = diff.x + from.x;
    pos.y = diff.y + from.y + bob;
    pos.z = diff.z + from.z;
    Hu3DModelPosSet(opening_StageModels.carrierLeft, pos.x - 250.0f - ratio * 400.0f, pos.y - 50.0f, pos.z);
    Hu3DModelPosSet(opening_StageModels.carrierRight, pos.x + 250.0f + ratio * 400.0f, pos.y - 50.0f, pos.z);
    Hu3DModelRotSet(opening_StageModels.carrierLeft, 0.0f, 90.0f - ratio * 180.0f, 0.0f);
    time += 1.0f;
    obj->rot.x = angle;
    obj->rot.y = time;
    if (time > 30.0f) {
        omDelObj(obj);
        Hu3DModelKill(opening_StageModels.carrierRight);
        Hu3DModelKill(opening_StageModels.carrierLeft);
    }
}

// The two carriers bring the sign of Mario along a curve.
void opening_MarioSignComeMain(omObjData *obj) {
    Vec from;
    Vec to;
    Vec pos;
    Vec diff;
    f32 angle;
    f32 time;
    f32 ratio;
    f32 bob;

    HuVecCopyXYZ(&to, obj->trans.x, obj->trans.y, obj->trans.z);
    HuVecCopy3F(&from, &to);
    from.y += 200.0f;
    from.z += 800.0f;
    angle = obj->rot.x;
    time = obj->rot.y;
    angle += 7.0f;
    if (angle > 360.0f) {
        angle -= 360.0f;
    }
    bob = sindf(angle) * 20.0f;
    ratio = time * 0.0125f;
    HuVecSubtract(&diff, &to, &from);
    pos.x = ratio * diff.x + from.x;
    pos.y = ratio * diff.y + ((ratio * 2.0f - 1.0f) * (ratio * 2.0f - 1.0f) - 1.0f) * 200.0 + bob + from.y;
    pos.z = ratio * diff.z + from.z;
    Hu3DModelPosSet(opening_StageModels.marioSign, pos.x, pos.y, pos.z);
    Hu3DModelPosSet(opening_StageModels.carrierLeft, pos.x - 250.0f, pos.y - 50.0f, pos.z);
    Hu3DModelPosSet(opening_StageModels.carrierRight, pos.x + 250.0f, pos.y - 50.0f, pos.z);
    time += 1.0f;
    obj->rot.x = angle;
    obj->rot.y = time;
    if (time > 80.0f) {
        obj->func = opening_MarioSignLeaveMain;
        obj->rot.y = 0.0f;
    }
}

// Starts that.
omObjData *opening_MarioSignStart(void) {
    omObjData *obj = omAddObj(6, 0, 0, -1, opening_MarioSignComeMain);
    Vec pos;

    HuVecCopyXYZ(&pos, 0.0f, 370.0f, 230.0f);
    omSetTra(obj, pos.x, pos.y, pos.z);
    obj->rot.x = obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    return obj;
}

// The two carriers let go of the sign of Wario and fly away.
void opening_WarioSignLeaveMain(omObjData *obj) {
    Vec from;
    Vec to;
    Vec pos;
    Vec diff;
    f32 angle;
    f32 time;
    f32 ratio;
    f32 bob;

    HuVecCopyXYZ(&from, obj->trans.x, obj->trans.y, obj->trans.z);
    to.x = from.x;
    to.y = from.y + 200.0f;
    to.z = from.z - -200.0f;
    angle = obj->rot.x;
    time = obj->rot.y;
    ratio = time * 0.05f;
    angle += 7.0f;
    if (angle > 360.0f) {
        angle -= 360.0f;
    }
    bob = sindf(angle) * 20.0f;
    HuVecSubtract(&diff, &to, &from);
    pos.x = ratio * diff.x + from.x;
    pos.y = ratio * diff.y * ratio + from.y + bob;
    pos.z = ratio * diff.z + from.z;
    Hu3DModelPosSet(opening_StageModels.carrierLeft, pos.x - 250.0f, pos.y - 50.0f, pos.z);
    Hu3DModelPosSet(opening_StageModels.carrierRight, pos.x + 250.0f, pos.y - 50.0f, pos.z);
    time += 1.0f;
    obj->rot.x = angle;
    obj->rot.y = time;
    if (time > 20.0f) {
        omDelObj(obj);
        Hu3DModelKill(opening_StageModels.carrierRight);
        Hu3DModelKill(opening_StageModels.carrierLeft);
    }
}

// The two carriers bring the sign of Wario from below.
void opening_WarioSignComeMain(omObjData *obj) {
    Vec from;
    Vec to;
    Vec pos;
    Vec diff;
    f32 angle;
    f32 time;
    f32 ratio;
    f32 bob;

    HuVecCopyXYZ(&to, obj->trans.x, obj->trans.y, obj->trans.z);
    from.x = to.x;
    from.y = to.y - 600.0f;
    from.z = to.z - -300.0f;
    angle = obj->rot.x;
    time = obj->rot.y;
    angle += 7.0f;
    if (angle > 360.0f) {
        angle -= 360.0f;
    }
    bob = sindf(angle) * 20.0f;
    ratio = time * 0.025f;
    HuVecSubtract(&diff, &to, &from);
    pos.x = ratio * diff.x + from.x;
    pos.y = diff.y - (1.0f - ratio) * (1.0f - ratio) * diff.y + bob + from.y;
    pos.z = ratio * diff.z + from.z;
    Hu3DModelPosSet(opening_StageModels.warioSign, pos.x, pos.y, pos.z);
    Hu3DModelPosSet(opening_StageModels.carrierLeft, pos.x - 250.0f, pos.y - 50.0f, pos.z);
    Hu3DModelPosSet(opening_StageModels.carrierRight, pos.x + 250.0f, pos.y - 50.0f, pos.z);
    time += 1.0f;
    obj->rot.x = angle;
    obj->rot.y = time;
    if (time > 40.0f) {
        omSetTra(obj, pos.x, pos.y - bob, pos.z);
        obj->func = opening_WarioSignLeaveMain;
        obj->rot.y = 0.0f;
    }
}

// Loads the sign and starts that.
omObjData *opening_WarioSignStart(void) {
    omObjData *obj = omAddObj(6, 0, 0, -1, opening_WarioSignComeMain);
    Vec pos;

    HuVecCopyXYZ(&pos, 0.0f, 370.0f, 230.0f);
    opening_StageModels.warioSign = opening_StageModelCreate(opening_StageTbl[10].file, pos.x, pos.y, pos.z, 1.0f, 0x6A9);
    omSetTra(obj, pos.x, pos.y, pos.z);
    obj->rot.x = obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    return obj;
}

// The sign of Peach bobs until it hangs still.
void opening_PeachSignBounceMain(omObjData *obj) {
    Vec center;
    Vec pos;
    f32 angle;
    f32 time;
    f32 ratio;
    f32 bounce;

    HuVecCopyXYZ(&center, obj->trans.x, obj->trans.y, obj->trans.z);
    angle = obj->rot.x;
    time = obj->rot.y;
    angle += 19.0f;
    if (angle > 360.0f) {
        angle -= 360.0f;
    }
    ratio = time * 0.016666668f;
    bounce = (1.0f - ratio) * -15.0f * cosdf(angle);
    pos.x = center.x;
    pos.y = bounce + center.y;
    pos.z = center.z;
    Hu3DModelPosSet(opening_StageModels.peachSign, pos.x, pos.y, pos.z + 50.0f);
    time += 1.0f;
    obj->rot.x = angle;
    obj->rot.y = time;
    if (time > 60.0f) {
        HuVecCopyXYZ(&opening_PeachSignPos, pos.x, pos.y, pos.z);
        omDelObj(obj);
    }
}

// The sign of Peach comes down.
void opening_PeachSignComeMain(omObjData *obj) {
    Vec from;
    Vec to;
    Vec pos;
    Vec diff;
    f32 time = obj->rot.y;
    f32 ratio;

    HuVecCopyXYZ(&to, obj->trans.x, obj->trans.y, obj->trans.z);
    HuVecCopyXYZ(&from, to.x, to.y + 300.0f, to.z);
    HuVecSubtract(&diff, &to, &from);
    ratio = time * 0.05f;
    pos.x = ratio * diff.x + from.x;
    pos.y = ratio * diff.y + from.y;
    pos.z = ratio * diff.z + from.z;
    Hu3DModelPosSet(opening_StageModels.peachSign, pos.x, pos.y, pos.z + 50.0);
    time += 1.0f;
    obj->rot.y = time;
    if (time > 20.0f) {
        omSetTra(obj, pos.x, pos.y, pos.z);
        obj->func = opening_PeachSignBounceMain;
        obj->rot.x = 0.0f;
        obj->rot.y = 0.0f;
    }
}

// Loads the sign and starts that.
omObjData *opening_PeachSignStart(void) {
    omObjData *obj = omAddObj(6, 0, 0, -1, opening_PeachSignComeMain);
    Vec pos;

    HuVecCopyXYZ(&pos, 0.0f, 320.0f, 260.0f);
    opening_StageModels.peachSign = opening_StageModelCreate(opening_StageTbl[11].file, pos.x, pos.y, pos.z + 50.0f, 1.0f, 0x6A9);
    omSetTra(obj, pos.x, pos.y, pos.z);
    obj->rot.x = obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    return obj;
}

// The sign of Mario bursts into its faces, with a sound.
void opening_MarioSignExplodeProc(void) {
    f32 ratio = 0.0f;
    f32 angle = 0.0f;
    f32 speed = 1.0f;
    s32 i;

    opening_FXPlay(201);
    for (i = 0; i < 40; i++) {
        Hu3DExplodeSpinAngle = angle;
        Hu3DModelExplodeSet(opening_StageModels.marioSign, ratio, speed, 2);
        angle += 39.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        ratio += 0.035f;
        speed += (10.0f - speed) / 30.0f;
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(opening_StageModels.marioSign, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelKill(opening_StageModels.marioSign);
    HuPrcEnd();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Starts that.
void opening_MarioSignExplodeStart(void) {
    HmfModelObjAttrSet(opening_StageModels.marioSign, 0x22000, 0x20000);
    Hu3DModelRemakeStatic(opening_StageModels.marioSign);
    Hu3DModelVtxBufferCopy(opening_StageModels.marioSign);
    Hu3DModelDynamicFree(opening_StageModels.marioSign);
    omAddPrcObj(opening_MarioSignExplodeProc, 1000, 0, 0);
}

// The sign of Wario swings, falls and bounces off the floor.
void opening_WarioSignFallProc(void) {
    Vec top;
    Vec floor;
    Vec pos;
    f32 angle;
    f32 ratio;
    f32 speed;
    f32 swing;
    s32 i;

    HuVecCopyXYZ(&pos, 0.0f, 320.0f, 230.0f);
    angle = 0.0f;
    for (i = 0; i < 40; i++) {
        angle += 39.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        swing = cosdf(angle) * 10.0f;
        pos.z -= -5.0f;
        Hu3DModelRotSet(opening_StageModels.warioSign, 0.0f, 0.0f, swing);
        Hu3DModelPosSet(opening_StageModels.warioSign, pos.x, pos.y, pos.z);
        HuPrcVSleep();
    }
    HuVecCopy3F(&top, &pos);
    HuVecCopyXYZ(&floor, top.x, 0.0f, top.z);
    for (i = 0; i < 40; i++) {
        ratio = i * 0.025f;
        angle += 9.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        pos.y -= 20.0f;
        pos.z -= -5.0f;
        swing = (ratio * 15.0f + 15.0f) * cosdf(angle);
        Hu3DModelRotSet(opening_StageModels.warioSign, 0.0f, 0.0f, swing);
        if (pos.y < 100.0f) {
            Hu3DModelPosSet(opening_StageModels.warioSign, pos.x, 100.0f, pos.z);
            HuPrcVSleep();
            break;
        }
        Hu3DModelPosSet(opening_StageModels.warioSign, pos.x, pos.y, pos.z);
        HuPrcVSleep();
    }
    opening_FXPlay(202);
    speed = 20.0f;
    for (i = 0; i < 40; i++) {
        ratio = i * 0.025f;
        angle += 9.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        Hu3DModelPosSet(opening_StageModels.warioSign, pos.x, pos.y, pos.z);
        pos.y = speed + pos.y;
        pos.z += -5.0f;
        swing = (ratio * 15.0f + 15.0f) * cosdf(angle);
        speed -= 4.0000005f;
        Hu3DModelRotSet(opening_StageModels.warioSign, 0.0f, 0.0f, swing);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(opening_StageModels.warioSign, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
    Hu3DModelKill(opening_StageModels.warioSign);
    HuPrcEnd();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Starts that.
void opening_WarioSignFallStart(void) {
    omAddPrcObj(opening_WarioSignFallProc, 1000, 0, 0);
}

// The sign of Peach is pulled up.
void opening_PeachSignRiseProc(void) {
    Vec from;
    Vec to;
    Vec diff;
    Vec pos;
    f32 ratio;
    s32 i;

    HuVecCopy3F(&from, &opening_PeachSignPos);
    HuVecCopy3F(&to, &from);
    to.y += 300.0f;
    HuVecSubtract(&diff, &to, &from);
    for (i = 0; i < 60; i++) {
        ratio = i * 0.016666668f;
        pos.x = ratio * diff.x + from.x;
        pos.y = ratio * diff.y + from.y;
        pos.z = ratio * diff.z + from.z;
        Hu3DModelPosSet(opening_StageModels.peachSign, pos.x, pos.y, pos.z + 50.0f);
        HuPrcVSleep();
    }
    Hu3DModelKill(opening_StageModels.peachSign);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Starts that.
Process *opening_PeachSignRiseStart(void) {
    return omAddPrcObj(opening_PeachSignRiseProc, 1000, 0, 0);
}

// Keeps the hanger above Wario.
void opening_HangerFollow(omObjData *obj) {
    Hu3DModelPosSet(opening_StageModels.hanger, opening_Actors[ACTOR_WARIO]->coords.x, opening_Actors[ACTOR_WARIO]->coords.y + 600.0, opening_Actors[ACTOR_WARIO]->coords.z);
}

// Loads the hanger on which Wario comes down.
omObjData *opening_HangerCreate(void) {
    Vec pos;
    s32 file;

    HuVecCopy3F(&pos, &opening_Actors[ACTOR_WARIO]->coords);
    file = opening_StageTbl[7].file;
    opening_StageModels.hanger = opening_StageModelCreate(file, pos.x, pos.y + 600.0f, pos.z, 1.0f, 0x6A9);
    Hu3DModelRotSet(opening_StageModels.hanger, 0.0f, 90.0f, 0.0f);
    return omAddObj(6, 0, 0, -1, opening_HangerFollow);
}

// The hanger rises and vanishes.
void opening_HangerLeaveMain(omObjData *obj) {
    f32 ratio = obj->rot.x * 0.033333335f;

    Hu3DModelPosSet(opening_StageModels.hanger, obj->trans.x, obj->trans.y + ratio * 300.0, obj->trans.z);
    if (obj->rot.x > 30.0f) {
        Hu3DModelKill(opening_StageModels.hanger);
        omDelObj(obj);
    }
    obj->rot.x += 1.0f;
}

// Starts that.
omObjData *opening_HangerLeave(f32 x, f32 y, f32 z) {
    omObjData *obj = omAddObj(6, 0, 0, -1, opening_HangerLeaveMain);

    obj->rot.x = 0.0f;
    omSetTra(obj, x, y + 600.0f, z);
    return obj;
}

// The rope of Peach goes up and vanishes.
void opening_RopeLeaveMain(omObjData *obj) {
    f32 ratio = obj->rot.x * 0.06666667f;
    Vec pos;
    Vec from;
    Vec to;

    HuVecCopy3F(&pos, &opening_Actors[ACTOR_PEACH]->coords);
    HuVecCopyXYZ(&from, obj->trans.x, obj->trans.y, obj->trans.z);
    HuVecCopy3F(&to, &from);
    to.y = from.y + 600.0f;
    HuVecCopyXYZ(&pos, from.x, (to.y - from.y) * ratio + from.y, from.z);
    Hu3DModelPosSet(opening_StageModels.rope, pos.x, pos.y, pos.z);
    if (obj->rot.x >= 15.0f) {
        Hu3DModelKill(opening_StageModels.rope);
        omDelObj(obj);
    }
    obj->rot.x += 1.0f;
}

// Starts that.
omObjData *opening_RopeLeaveStart(void) {
    omObjData *obj = omAddObj(6, 0, 0, -1, opening_RopeLeaveMain);

    obj->rot.x = 0.0f;
    return obj;
}

// Creates a puff of fire.
omObjData *opening_PuffCreate(s16 effect, f32 x, f32 y, f32 z, f32 scale) {
    omObjData *obj = omAddObj(6, 0, 0, -1, opening_PuffMain);
    OpeningPuff *puff = (OpeningPuff *) obj;
    // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it; no order of the other variables does without it.
    s32 unused[2];
    s16 model;
    u16 newEffect;
    void *data;

    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    obj->rot.x = 0.0f;
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    obj->scale.x = 0.0f;
    obj->scale.y = 0.0f;
    obj->scale.z = scale;
    if (effect != -1) {
        newEffect = HmfSprModelLink(effect, 8);
        HmfSprColorSet(newEffect, 0xF0, 0x40, 8);
        HmfSprAlphaSet(newEffect, 0xA0);
        model = HmfSprData[(s16) newEffect].model;
    } else {
        data = DataRead(0xA0226);
        newEffect = HmfSprModelCreate(data, 0xA89, 8);
        HmfSprColorSet(newEffect, 0xF0, 0x40, 8);
        HmfSprAlphaSet(newEffect, 0x80);
        model = HmfSprData[(s16) newEffect].model;
        DataClose(data);
    }
    puff->model[0] = model >> 8;
    puff->model[1] = model;
    puff->effect[0] = newEffect >> 8;
    puff->effect[1] = newEffect;
    Hu3DModelPosSet(model, x, y, z);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(model, scale, scale, scale);
    HmfModelObjAttrSet(model, 0x70000000, 0x70000000);
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
    Hu3DMotionAttrChange(model, HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    return obj;
}

// Moves the puff.
void opening_PuffMain(omObjData *obj) {
    OpeningPuff *puff = (OpeningPuff *) obj;
    s16 model = (puff->model[0] << 8) | puff->model[1];
    s16 effect = (puff->effect[0] << 8) | puff->effect[1];

    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
    puff->pos.x += puff->speed.x;
    puff->pos.y += puff->speed.y;
    puff->pos.z += puff->speed.z;
    puff->scale += rand8() * (0.00039215689f) + 0.15f;
    if (puff->pos.y < 40.0f) {
        puff->pos.y = 40.0f;
    }
    Hu3DModelPosSet(model, puff->pos.x, puff->pos.y, puff->pos.z);
    Hu3DModelScaleSet(model, puff->scale, puff->scale, puff->scale);
    puff->time += 1.0f;
    if (puff->time > 12.0f) {
        HmfSprKill(effect);
        omDelObj(obj);
    }
}

// Creates a puff of fire before a figure.
omObjData *opening_PuffThrow(s16 effect, Vec *pos, Vec *rot, f32 scale) {
    Vec dir;
    Vec speed = {0.0f, -20.93f, 48.1f};
    Vec offset = {0.0f, 175.0f, 100.0f};
    omObjData *obj;

    HuVecCopy3F(&dir, rot);
    dir.y = 0.0f;
    HuVecNormalize3F(&dir);
    offset.x = dir.x * offset.z + pos->x;
    offset.y = offset.y + pos->y;
    offset.z = dir.z * offset.z + pos->z;
    dir.x = dir.x * speed.z;
    dir.y = speed.y;
    dir.z = dir.z * speed.z;
    obj = opening_PuffCreate(effect, offset.x, offset.y, offset.z, scale);
    obj->rot.x = dir.x;
    obj->rot.y = dir.y;
    obj->rot.z = dir.z;
    return obj;
}

// Bowser ends his fire with another motion.
void opening_BowserFireEnd(omObjData *obj) {
    f32 time = obj->rot.x;

    if (time >= 20.0f) {
        MBMotionShiftSet(opening_Actors[ACTOR_BOWSER], 1, 8, 16, 2);
        opening_FaceSet2(opening_Actors[ACTOR_BOWSER]->omObj1->model[0], 9, opening_BowserFaceB);
        omDelObj(obj);
    } else {
        time += 1.0f;
        obj->rot.x = time;
    }
}

// Third part of the fire: he turns to the other side.
void opening_BowserFireMain3(omObjData *obj) {
    f32 time = obj->rot.x;
    Vec pos;
    Vec rot;
    omObjData *puff;

    HuVecCopyXYZ(&pos, 0.0f, 0.0f, -190.0f);
    HuVecCopy3F(&rot, &opening_Actors[ACTOR_BOWSER]->rot);
    if ((obj->work[0] & 0x11) == 0) {
        puff = opening_PuffThrow((obj->work[2] << 8) | obj->work[3], &pos, &rot, 1.0f);
        obj->work[2] = puff->work[2];
        obj->work[3] = puff->work[3];
    }
    obj->work[0] = (obj->work[0] + 1) & 0xF;
    if (time >= 75.0f) {
        MBMotionShiftSet(opening_Actors[ACTOR_BOWSER], 1, 8, 16, 2);
        rot.x = opening_Actors[ACTOR_BOWSER]->coords.x - 0.5f;
        rot.y = 0.0f;
        rot.z = opening_Actors[ACTOR_BOWSER]->coords.z + 1.0f;
        HuVecCopy3F(&rot, &gCameraList->pos);
        opening_ObjTurnStart(opening_Actors[ACTOR_BOWSER], rot.x, rot.y, rot.z, 20.0f);
        obj->func = opening_BowserFireEnd;
        obj->rot.x = 0.0f;
    } else {
        time += 1.0f;
        obj->rot.x = time;
    }
}

// Second part: he turns to the first side.
void opening_BowserFireMain2(omObjData *obj) {
    f32 time = obj->rot.x;
    Vec pos;
    Vec rot;
    omObjData *puff;

    HuVecCopyXYZ(&pos, 0.0f, 0.0f, -190.0f);
    HuVecCopy3F(&rot, &opening_Actors[ACTOR_BOWSER]->rot);
    if ((obj->work[0] & 0x11) == 0) {
        puff = opening_PuffThrow((obj->work[2] << 8) | obj->work[3], &pos, &rot, 1.0f);
        obj->work[2] = puff->work[2];
        obj->work[3] = puff->work[3];
    }
    obj->work[0] = (obj->work[0] + 1) & 0xF;
    if (time >= 35.0f) {
        MBMotionShiftSet(opening_Actors[ACTOR_BOWSER], 4, 8, 8, 2);
        rot.x = opening_Actors[ACTOR_BOWSER]->coords.x + 0.5f;
        rot.y = 0.0f;
        rot.z = opening_Actors[ACTOR_BOWSER]->coords.z + 1.0f;
        opening_ObjTurnStart(opening_Actors[ACTOR_BOWSER], rot.x, rot.y, rot.z, 70.0f);
        obj->func = opening_BowserFireMain3;
        obj->rot.x = 0.0f;
    } else {
        time += 1.0f;
        obj->rot.x = time;
    }
}

// First part: he breathes to the front.
void opening_BowserFireMain1(omObjData *obj) {
    f32 time = obj->rot.x;
    Vec pos;
    Vec rot;
    omObjData *puff;

    HuVecCopyXYZ(&pos, 0.0f, 0.0f, -190.0f);
    HuVecCopyXYZ(&rot, 0.0f, 0.0f, 1.0f);
    if ((obj->work[0] & 0x11) == 0) {
        puff = opening_PuffThrow((obj->work[2] << 8) | obj->work[3], &pos, &rot, 1.0f);
        obj->work[2] = puff->work[2];
        obj->work[3] = puff->work[3];
    }
    obj->work[0] = (obj->work[0] + 1) & 0xF;
    if (time >= 20.0f) {
        MBMotionShiftSet(opening_Actors[ACTOR_BOWSER], 4, 8, 8, 2);
        rot.x = opening_Actors[ACTOR_BOWSER]->coords.x - 0.5f;
        rot.y = 0.0f;
        rot.z = opening_Actors[ACTOR_BOWSER]->coords.z + 1.0f;
        opening_ObjTurnStart(opening_Actors[ACTOR_BOWSER], rot.x, rot.y, rot.z, 35.0f);
        obj->func = opening_BowserFireMain2;
        obj->rot.x = 0.0f;
    } else {
        obj->work[0] = 0;
        time += 1.0f;
        obj->rot.x = time;
    }
}

// Starts the fire of Bowser.
omObjData *opening_BowserFireStart(void) {
    omObjData *obj = omAddObj(6, 0, 0, -1, opening_BowserFireMain1);
    omObjData *puff;
    Vec pos;
    Vec rot;

    HuVecCopyXYZ(&pos, 0.0f, 0.0f, -190.0f);
    HuVecCopyXYZ(&rot, 0.0f, 0.0f, 1.0f);
    rot.x += rand8() * (0.02f / 255.0f);
    puff = opening_PuffThrow(-1, &pos, &rot, 1.0f);
    obj->work[2] = puff->work[2];
    obj->work[3] = puff->work[3];
    obj->work[0] = 0;
    obj->rot.x = 0.0f;
    return obj;
}

// Closes the message after some frames.
void opening_MesTimerMain(omObjData *obj) {
    s32 changeMotion = obj->work[0];

    if (obj->rot.x >= obj->rot.y) {
        opening_MesClose();
        omDelObj(obj);
        if (changeMotion) {
            MBMotionShiftSet(opening_Actors[ACTOR_TOAD], 0, 8, 8, 2);
        }
    }
    obj->rot.x += 1.0f;
}

// Shows a message for some frames.
omObjData *opening_MesTimer(s32 mes, s32 frames) {
    omObjData *obj;

    opening_MesExec(mes, 0, TRUE);
    obj = omAddObj(6, 0, 0, -1, opening_MesTimerMain);
    obj->rot.x = 0.0f;
    obj->rot.y = frames;
    obj->work[0] = FALSE;
    return obj;
}

// The same, then Toad stops talking.
void opening_MesTimerMotion(s32 mes, s32 frames) {
    opening_MesTimer(mes, frames)->work[0] = TRUE;
}

// Keeps the spotlight on Wario.
void opening_SpotFollowMain(omObjData *obj) {
    Vec2f screen;

    Hu3DCam3DToScreen(0, &opening_Actors[ACTOR_WARIO]->coords, &screen);
    opening_SpotShow(0, screen.x / 2.0f, screen.y / 2.0f, NULL);
}

// Starts that.
omObjData *opening_SpotFollowCreate(void) {
    return omAddObj(6, 0, 0, -1, opening_SpotFollowMain);
}

// Frees the first face textures of a character.
void opening_FaceAnimKill1(s32 index) {
    if (HuTexAnimCharSlot[index][1] != 0xFF) {
        HmfAnimKill(HuTexAnimCharSlot[index][1]);
        HmfAnimKill(HuCharTexAnimTbl[index][1]);
        HuTexAnimCharSlot[index][1] = 0xFF;
    }
}

// Frees the second face textures of a character.
void opening_FaceAnimKill2(s32 index) {
    if (HuTexAnimCharSlot[index][2] != 0xFF) {
        HmfAnimKill(HuTexAnimCharSlot[index][2]);
        HmfAnimKill(HuCharTexAnimTbl[index][2]);
        HuTexAnimCharSlot[index][2] = 0xFF;
    }
}

// Sets a texture of the first face part.
void opening_FaceSet1(s16 model, s16 index, s32 value) {
    HuCharTexAnimLoad(model, 1, index, value);
}

// Sets a texture of the second face part.
void opening_FaceSet2(s16 model, s16 index, s32 value) {
    HuCharTexAnimLoad(model, 2, index, value);
}

// Sets a face of a character.
void opening_FaceCharSet(s16 model, s16 character, s16 index) {
    HuCharTexAnimLoad(model, 1, character, HuCharFaceDataNo2Get(character, 1, index));
}

// Loads a figure.
Object *opening_ObjCreate(s32 file, s32 flags, f32 scale, f32 shadowScale, s32 *motions) {
    return MBModelFileCreate(file, flags, scale, shadowScale, motions);
}

// Clears the list of motions.
void opening_MotionInit(void) {
    OpeningMotion *motions;
    u32 i;
    s32 j;

    for (i = 0; i < 9; i++) {
        motions = opening_ActorTbl[opening_MotionNumTbl[i].character].motions;
        for (j = 0; j < opening_MotionNumTbl[i].count; j++) {
            motions[j].handle = -1;
        }
    }
}

// Loads a motion file.
s32 opening_MotionFileLoad(s32 file) {
    return Hu3DMotionCreate(DataRead(file), 0x6AD);
}

// Loads a motion of a character.
void opening_MotionLoad(s32 character, s32 index) {
    OpeningMotion *motions = opening_ActorTbl[character].motions;

    motions[index].handle = opening_MotionFileLoad(motions[index].file);
}

// Frees a motion of a character.
void opening_MotionKill(s32 character, s32 index) {
    OpeningMotion *motions = opening_ActorTbl[character].motions;

    Hu3DMotionKill(motions[index].handle);
    motions[index].handle = -1;
}

// Motion of a character.
s32 opening_MotionGet(s32 character, s32 index) {
    return opening_ActorTbl[character].motions[index].handle;
}

// Blends to a motion.
void opening_MotionShiftSet(s32 character, s32 index, s16 frame, s16 time, s16 attr) {
    s32 motion = opening_MotionGet(character, index);

    Hu3DMotionShiftSet(opening_Actors[character]->omObj1->model[0], motion, frame, time, attr);
}

// Starts a motion at once.
void opening_MotionSet(s32 character, s32 index, s16 attr) {
    s32 motion = opening_MotionGet(character, index);

    Hu3DMotionSet(opening_Actors[character]->omObj1->model[0], motion);
    Hu3DMotionAttrChange(opening_Actors[character]->omObj1->model[0], -1, attr);
}

// Plays music unless the scene is ending.
s32 opening_MusicPlay(s32 musicId) {
    s32 state = opening_StateGet();

    if (state >= 5) {
        return -1;
    }
    if (state < 0) {
        return -1;
    }
    return PlayMusic(musicId);
}

// Plays a sound unless the scene is ending.
s32 opening_FXPlay(s32 seId) {
    s32 state = opening_StateGet();

    if (state >= 5) {
        return -1;
    }
    if (state < 0) {
        return -1;
    }
    return HuAudFXPlay(seId);
}

