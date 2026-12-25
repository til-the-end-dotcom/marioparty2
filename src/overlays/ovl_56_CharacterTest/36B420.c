/*
 * A test screen for the motions of the six characters. A and B go through the motions, C left and right through the
 * characters, C down shows another model of the character, C up another set. Controller 2 stops the motion and steps
 * it.
 * L and R leave. Mario Party 3 has the same screen (overlay mchar).
 */
#include "common.h"
#include "types.h"
#include "game/pause.h"
#include "engine/debug.h"
#include "game/effect.h"
#include "libfuncs.h"

#define MOTION_MAX 209

typedef struct CharMotion {
    /* 0x00 */ s32 current;
    /* 0x04 */ s32 previous;
} CharMotion;

extern u16 mChar_ExitF; // the screen ends
extern Vec mChar_CameraRot; // direction of the camera
extern s16 mChar_CharDirTbl[]; // folder of the motions of each character
extern s16 mChar_CharNo; // character that is shown
extern s16 mChar_LodNo; // which of the three models: near, middle or far
extern s32 mChar_CharModels[][3]; // three models of each character
extern CharMotion mChar_CharMotions[]; // motion of each character
extern u16 mChar_ModelSetNo; // set of models that is loaded
extern u8 mChar_StartCount; // counts START, not used
extern u8 mChar_LoadWait; // frames until the next set of models is loaded
extern s16 mChar_MotionNo; // motion that is shown
extern u8 mChar_HelpDispF; // is the text shown
extern char *mChar_MotionNameTbl[]; // names of the motions
extern char mChar_MotionText[]; // number and name of the motion
extern s32 mChar_ModelFileTbl[]; // models of each character

void mChar_ExitCheck(omObjData *);
void mChar_Exit(omObjData *);
void mChar_CameraReset(void);
void mChar_Init(omObjData *);
void mChar_CameraMain(omObjData *);
void mChar_Main(omObjData *);
void mChar_ModelLoad(s16 set);
void mChar_MotionLoad(s16);

// Overlay entry of the test screen for the motions of the characters.
void mChar_OvlEntry(void) {
    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(0x19);
    omInitObjMan(0x33, 0);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    omAddObj(0x2710, 0, 0, -1, mChar_ExitCheck);
    HmfLightMaxSet(3);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0x40, 0x40, 0x60);
    HmfLightDirSet(1, -100.0f, 100.0f, 100.0f);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightColorSet(3, 0, 0, 0);
    mChar_CameraReset();
    omAddObj(0x7D0, 10, 10, -1, mChar_Init);
    omAddObj(0x7D0, 0, 0, -1, mChar_CameraMain);
    InitFadeIn(0, 0x10);
    Hu3DBackClearSet(1);
    CharVoiceInit();
}

// Loads the first set of models.
void mChar_Init(omObjData *obj) {
    s16 i;

    obj->model[0] = -1;
    for (i = 0; i < 6; i++) {
        mChar_CharModels[i][0] = mChar_CharModels[i][1] = mChar_CharModels[i][2] = mChar_CharMotions[i].current = mChar_CharMotions[i].previous = -1;
    }
    mChar_ModelSetNo = 0;
    mChar_ModelLoad(0);
    Hu3DModelAttrChange(mChar_CharModels[mChar_CharNo][mChar_LodNo], HU3D_ATTR_DISPOFF, 0);
    Hu3DMotionAttrChange(mChar_CharModels[mChar_CharNo][mChar_LodNo], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
    obj->func = mChar_Main;
}

// Text that the tables of this overlay point to
const char mChar_Name_C000_066[] = "C000_066";
const char mChar_Name_C000_065[] = "C000_065";
const char mChar_Name_C000_064[] = "C000_064";
const char mChar_Name_C000_063[] = "C000_063";
const char mChar_Name_C000_062[] = "C000_062";
const char mChar_Name_C000_061[] = "C000_061";
const char mChar_Name_C000_060[] = "C000_060";
const char mChar_Name_C000_059[] = "C000_059";
const char mChar_Name_C000_016[] = "C000_016";
const char mChar_Name_C000_015[] = "C000_015";
const char mChar_Name_C000_334[] = "C000_334";
const char mChar_Name_C000_333[] = "C000_333";
const char mChar_Name_C000_332[] = "C000_332";
const char mChar_Name_C000_331[] = "C000_331";
const char mChar_Name_C000_330[] = "C000_330";
const char mChar_Name_C000_329[] = "C000_329";
const char mChar_Name_C000_328[] = "C000_328";
const char mChar_Name_C000_327[] = "C000_327";
const char mChar_Name_C000_326[] = "C000_326";
const char mChar_Name_C000_325[] = "C000_325";
const char mChar_Name_C000_324[] = "C000_324";
const char mChar_Name_C000_323[] = "C000_323";
const char mChar_Name_C000_322[] = "C000_322";
const char mChar_Name_C000_321[] = "C000_321";
const char mChar_Name_C000_320[] = "C000_320";
const char mChar_Name_C000_319[] = "C000_319";
const char mChar_Name_C000_318[] = "C000_318";
const char mChar_Name_C000_317[] = "C000_317";
const char mChar_Name_C000_316[] = "C000_316";
const char mChar_Name_C000_315[] = "C000_315";
const char mChar_Name_C000_314[] = "C000_314";
const char mChar_Name_C000_313[] = "C000_313";
const char mChar_Name_C000_312[] = "C000_312";
const char mChar_Name_C000_311[] = "C000_311";
const char mChar_Name_C000_310[] = "C000_310";
const char mChar_Name_C000_309[] = "C000_309";
const char mChar_Name_C000_308[] = "C000_308";
const char mChar_Name_C000_307[] = "C000_307";
const char mChar_Name_C000_306[] = "C000_306";
const char mChar_Name_C000_305[] = "C000_305";
const char mChar_Name_C000_304[] = "C000_304";
const char mChar_Name_C000_303[] = "C000_303";
const char mChar_Name_C000_302[] = "C000_302";
const char mChar_Name_C000_301[] = "C000_301";
const char mChar_Name_C000_300[] = "C000_300";
const char mChar_Name_C000_299[] = "C000_299";
const char mChar_Name_C000_298[] = "C000_298";
const char mChar_Name_C000_297[] = "C000_297";
const char mChar_Name_C000_296[] = "C000_296";
const char mChar_Name_C000_295[] = "C000_295";
const char mChar_Name_C000_294[] = "C000_294";
const char mChar_Name_C000_293[] = "C000_293";
const char mChar_Name_C000_292[] = "C000_292";
const char mChar_Name_C000_291[] = "C000_291";
const char mChar_Name_C000_290[] = "C000_290";
const char mChar_Name_C000_289[] = "C000_289";
const char mChar_Name_C000_288[] = "C000_288";
const char mChar_Name_C000_287[] = "C000_287";
const char mChar_Name_C000_286[] = "C000_286";
const char mChar_Name_C000_285[] = "C000_285";
const char mChar_Name_C000_284[] = "C000_284";
const char mChar_Name_C000_283[] = "C000_283";
const char mChar_Name_C000_282[] = "C000_282";
const char mChar_Name_C000_281[] = "C000_281";
const char mChar_Name_C000_280[] = "C000_280";
const char mChar_Name_C000_279[] = "C000_279";
const char mChar_Name_C000_278[] = "C000_278";
const char mChar_Name_C000_277[] = "C000_277";
const char mChar_Name_C000_276[] = "C000_276";
const char mChar_Name_C000_275[] = "C000_275";
const char mChar_Name_C000_274[] = "C000_274";
const char mChar_Name_C000_273[] = "C000_273";
const char mChar_Name_C000_272[] = "C000_272";
const char mChar_Name_C000_271[] = "C000_271";
const char mChar_Name_C000_270[] = "C000_270";
const char mChar_Name_C000_268[] = "C000_268";
const char mChar_Name_C000_267[] = "C000_267";
const char mChar_Name_C000_266[] = "C000_266";
const char mChar_Name_C000_265[] = "C000_265";
const char mChar_Name_C000_264[] = "C000_264";
const char mChar_Name_C000_263[] = "C000_263";
const char mChar_Name_C000_262[] = "C000_262";
const char mChar_Name_C000_261[] = "C000_261";
const char mChar_Name_C000_260[] = "C000_260";
const char mChar_Name_C000_259[] = "C000_259";
const char mChar_Name_C000_258[] = "C000_258";
const char mChar_Name_C000_257[] = "C000_257";
const char mChar_Name_C000_256[] = "C000_256";
const char mChar_Name_C000_255[] = "C000_255";
const char mChar_Name_C000_254[] = "C000_254";
const char mChar_Name_C000_253[] = "C000_253";
const char mChar_Name_C000_252[] = "C000_252";
const char mChar_Name_C000_251[] = "C000_251";
const char mChar_Name_C000_250[] = "C000_250";
const char mChar_Name_C000_248[] = "C000_248";
const char mChar_Name_C000_247[] = "C000_247";
const char mChar_Name_C000_246[] = "C000_246";
const char mChar_Name_C000_245[] = "C000_245";
const char mChar_Name_C000_244[] = "C000_244";
const char mChar_Name_C000_243[] = "C000_243";
const char mChar_Name_C000_242[] = "C000_242";
const char mChar_Name_C000_241[] = "C000_241";
const char mChar_Name_C000_239[] = "C000_239";
const char mChar_Name_C000_238[] = "C000_238";
const char mChar_Name_C000_237[] = "C000_237";
const char mChar_Name_C000_236[] = "C000_236";
const char mChar_Name_C000_235[] = "C000_235";
const char mChar_Name_C000_234[] = "C000_234";
const char mChar_Name_C000_233[] = "C000_233";
const char mChar_Name_C000_232[] = "C000_232";
const char mChar_Name_C000_231[] = "C000_231";
const char mChar_Name_C000_230[] = "C000_230";
const char mChar_Name_C000_229[] = "C000_229";
const char mChar_Name_C000_228[] = "C000_228";
const char mChar_Name_C000_227[] = "C000_227";
const char mChar_Name_C000_226[] = "C000_226";
const char mChar_Name_C000_225[] = "C000_225";
const char mChar_Name_C000_224[] = "C000_224";
const char mChar_Name_C000_223[] = "C000_223";
const char mChar_Name_C000_222[] = "C000_222";
const char mChar_Name_C000_221[] = "C000_221";
const char mChar_Name_C000_220[] = "C000_220";
const char mChar_Name_C000_219[] = "C000_219";
const char mChar_Name_C000_218[] = "C000_218";
const char mChar_Name_C000_217[] = "C000_217";
const char mChar_Name_C000_216[] = "C000_216";
const char mChar_Name_C000_215[] = "C000_215";
const char mChar_Name_C000_214[] = "C000_214";
const char mChar_Name_C000_213[] = "C000_213";
const char mChar_Name_C000_212[] = "C000_212";
const char mChar_Name_C000_211[] = "C000_211";
const char mChar_Name_C000_210[] = "C000_210";
const char mChar_Name_C000_209[] = "C000_209";
const char mChar_Name_C000_208[] = "C000_208";
const char mChar_Name_C000_207[] = "C000_207";
const char mChar_Name_C000_206[] = "C000_206";
const char mChar_Name_C000_205[] = "C000_205";
const char mChar_Name_C000_204[] = "C000_204";
const char mChar_Name_C000_203[] = "C000_203";
const char mChar_Name_C000_202[] = "C000_202";
const char mChar_Name_C000_201[] = "C000_201";
const char mChar_Name_C000_175[] = "C000_175";
const char mChar_Name_C000_174[] = "C000_174";
const char mChar_Name_C000_172[] = "C000_172";
const char mChar_Name_C000_171[] = "C000_171";
const char mChar_Name_C000_169[] = "C000_169";
const char mChar_Name_C000_149[] = "C000_149";
const char mChar_Name_C000_148[] = "C000_148";
const char mChar_Name_C000_144[] = "C000_144";
const char mChar_Name_C000_143[] = "C000_143";
const char mChar_Name_C000_142[] = "C000_142";
const char mChar_Name_C000_141[] = "C000_141";
const char mChar_Name_C000_140[] = "C000_140";
const char mChar_Name_C000_136[] = "C000_136";
const char mChar_Name_C000_135[] = "C000_135";
const char mChar_Name_C000_128[] = "C000_128";
const char mChar_Name_C000_124[] = "C000_124";
const char mChar_Name_C000_123[] = "C000_123";
const char mChar_Name_C000_122[] = "C000_122";
const char mChar_Name_C000_121[] = "C000_121";
const char mChar_Name_C000_118[] = "C000_118";
const char mChar_Name_C000_117[] = "C000_117";
const char mChar_Name_C000_116[] = "C000_116";
const char mChar_Name_C000_115[] = "C000_115";
const char mChar_Name_C000_114[] = "C000_114";
const char mChar_Name_C000_113[] = "C000_113";
const char mChar_Name_C000_107[] = "C000_107";
const char mChar_Name_C000_106[] = "C000_106";
const char mChar_Name_C000_104[] = "C000_104";
const char mChar_Name_C000_103[] = "C000_103";
const char mChar_Name_C000_102[] = "C000_102";
const char mChar_Name_C000_101[] = "C000_101";
const char mChar_Name_C000_100[] = "C000_100";
const char mChar_Name_C000_099[] = "C000_099";
const char mChar_Name_C000_098[] = "C000_098";
const char mChar_Name_C000_089[] = "C000_089";
const char mChar_Name_C000_088[] = "C000_088";
const char mChar_Name_C000_081[] = "C000_081";
const char mChar_Name_C000_080[] = "C000_080";
const char mChar_Name_C000_079[] = "C000_079";
const char mChar_Name_C000_078[] = "C000_078";
const char mChar_Name_C000_072[] = "C000_072";
const char mChar_Name_C000_071[] = "C000_071";
const char mChar_Name_C000_068[] = "C000_068";
const char mChar_Name_C000_053[] = "C000_053";
const char mChar_Name_C000_051[] = "C000_051";
const char mChar_Name_C000_048[] = "C000_048";
const char mChar_Name_C000_047[] = "C000_047";
const char mChar_Name_C000_039[] = "C000_039";
const char mChar_Name_C000_036[] = "C000_036";
const char mChar_Name_C000_030[] = "C000_030";
const char mChar_Name_C000_029[] = "C000_029";
const char mChar_Name_C000_028[] = "C000_028";
const char mChar_Name_C000_024[] = "C000_024";
const char mChar_Name_C000_023[] = "C000_023";
const char mChar_Name_C000_022[] = "C000_022";
const char mChar_Name_C000_020[] = "C000_020";
const char mChar_Name_C000_019[] = "C000_019";
const char mChar_Name_C000_017[] = "C000_017";
const char mChar_Name_C000_012[] = "C000_012";
const char mChar_Name_C000_011[] = "C000_011";
const char mChar_Name_C000_010[] = "C000_010";
const char mChar_Name_C000_009[] = "C000_009";
const char mChar_Name_C000_006[] = "C000_006";
const char mChar_Name_C000_005[] = "C000_005";
const char mChar_Name_C000_004[] = "C000_004";
const char mChar_Name_C000_003[] = "C000_003";
const char mChar_Name_C000_001[] = "C000_001";
const char mChar_Name_C000_000[] = "C000_000";

// Chooses character, model and motion with the controller.
void mChar_Main(omObjData *obj) {
    HmfModel *m;
    HmfModel *dst;
    s16 i;

    if (mChar_LoadWait != 0) {
        mChar_LoadWait--;
        if (mChar_LoadWait == 0) {
            mChar_ModelLoad(mChar_ModelSetNo);
            Hu3DModelAttrChange(mChar_CharModels[mChar_CharNo][mChar_LodNo], HU3D_ATTR_DISPOFF, 0);
            Hu3DMotionAttrChange(mChar_CharModels[mChar_CharNo][mChar_LodNo], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        }
    }
    if ((u16)ContBtnRep[0] & A_BUTTON) {
        mChar_MotionNo++;
        if (mChar_MotionNo >= MOTION_MAX) {
            mChar_MotionNo = 0;
        }
        mChar_MotionLoad(mChar_MotionNo);
        CharVoicePlay((mChar_CharDirTbl[mChar_CharNo] << 16) | mChar_MotionNo);
    }
    if (ContBtnRep[0] & B_BUTTON) {
        mChar_MotionNo--;
        if (mChar_MotionNo < 0) {
            mChar_MotionNo = MOTION_MAX - 1;
        }
        mChar_MotionLoad(mChar_MotionNo);
        CharVoicePlay((mChar_CharDirTbl[mChar_CharNo] << 16) | mChar_MotionNo);
    }
    if (HuPadBtnDown[0] & START_BUTTON) {
        mChar_StartCount++;
    }
    if (HuPadBtnDown[0] & D_CBUTTONS) {
        Hu3DModelAttrChange(mChar_CharModels[mChar_CharNo][mChar_LodNo], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        m = &HmfModelData[mChar_CharModels[mChar_CharNo][mChar_LodNo]];
        mChar_LodNo++;
        if (mChar_LodNo >= 3) {
            mChar_LodNo = 0;
        }
        Hu3DModelAttrChange(mChar_CharModels[mChar_CharNo][mChar_LodNo], HU3D_ATTR_DISPOFF, 0);
        dst = &HmfModelData[mChar_CharModels[mChar_CharNo][mChar_LodNo]];
        dst->motionNo = m->motionNo;
        dst->motionTime = m->motionTime;
        dst->motionAttr = m->motionAttr;
        dst->nextMotionTime = m->nextMotionTime;
        dst->nextMotionAttr = m->nextMotionAttr;
        dst->nextMotionNo = m->nextMotionNo;
    }
    if (HuPadBtnDown[0] & U_CBUTTONS) {
        for (i = 0; i < 6; i++) {
            if (mChar_CharModels[i][0] != -1) {
                Hu3DModelKill(mChar_CharModels[i][0]);
                Hu3DModelKill(mChar_CharModels[i][1]);
                Hu3DModelKill(mChar_CharModels[i][2]);
            }
        }
        mChar_ModelSetNo++;
        if (mChar_ModelSetNo >= 4) {
            mChar_ModelSetNo = 0;
        }
        mChar_LoadWait = 5;
    }
    if (HuPadBtnDown[0] & L_CBUTTONS) {
        Hu3DModelAttrChange(mChar_CharModels[mChar_CharNo][mChar_LodNo], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        mChar_CharNo++;
        if (mChar_CharNo >= 6) {
            mChar_CharNo = 0;
        }
        Hu3DModelAttrChange(mChar_CharModels[mChar_CharNo][mChar_LodNo], HU3D_ATTR_DISPOFF, 0);
        Hu3DMotionSet(mChar_CharModels[mChar_CharNo][mChar_LodNo], mChar_CharMotions[mChar_CharNo].current);
        Hu3DMotionAttrChange(mChar_CharModels[mChar_CharNo][mChar_LodNo], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        CharVoicePlay((mChar_CharDirTbl[mChar_CharNo] << 16) | mChar_MotionNo);
    }
    if (HuPadBtnDown[0] & R_CBUTTONS) {
        Hu3DModelAttrChange(mChar_CharModels[mChar_CharNo][mChar_LodNo], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        mChar_CharNo--;
        if (mChar_CharNo < 0) {
            mChar_CharNo = 5;
        }
        Hu3DModelAttrChange(mChar_CharModels[mChar_CharNo][mChar_LodNo], HU3D_ATTR_DISPOFF, 0);
        Hu3DMotionSet(mChar_CharModels[mChar_CharNo][mChar_LodNo], mChar_CharMotions[mChar_CharNo].current);
        Hu3DMotionAttrChange(mChar_CharModels[mChar_CharNo][mChar_LodNo], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
        CharVoicePlay((mChar_CharDirTbl[mChar_CharNo] << 16) | mChar_MotionNo);
    }
    if ((u16)ContBtnRep[1] & (A_BUTTON | B_BUTTON)) {
        m = &HmfModelData[mChar_CharModels[mChar_CharNo][mChar_LodNo]];
        if (ContBtnRep[1] & B_BUTTON) {
            m->motionAttr |= 4;
        }
        m->motionAttr &= ~1;
        m->motionTime = Hu3DMotionTimeNext(&Hu3DMotionData[m->motionNo], m->motionAttr, m->motionTime, m->motionStart, 2.0f * m->motionSpeed);
        m->nextMotionTime = Hu3DMotionTimeNext(&Hu3DMotionData[m->nextMotionNo], m->nextMotionAttr, m->nextMotionTime, m->nextMotionStart, 2.0f * m->nextMotionSpeed);
        m->motionAttr = (m->motionAttr & ~4) | 1;
    }
    if ((HuPadBtn[0] & (L_TRIG | R_TRIG)) == (L_TRIG | R_TRIG)) {
        mChar_ExitF = 1;
    }
    if (HuPadBtnDown[1] & START_BUTTON) {
        mChar_HelpDispF = !mChar_HelpDispF;
    }
    if (mChar_HelpDispF != 0) {
        m = &HmfModelData[mChar_CharModels[mChar_CharNo][mChar_LodNo]];
        fontcolor = 15;
        sprintf(mChar_MotionText, "MOTIONNO.%3d <%s>", mChar_MotionNo, mChar_MotionNameTbl[mChar_MotionNo]);
        DrawDebugText(24, 182, mChar_MotionText);
        sprintf(mChar_MotionText, "CENTER:%3.3f,%3.3f,%3.3f", Center.x, Center.y, Center.z);
        DrawDebugText(24, 190, mChar_MotionText);
        sprintf(mChar_MotionText, "ROTATE:%3.3f,%3.3f,%3.3f", CRot.x, CRot.y, CRot.z);
        DrawDebugText(24, 198, mChar_MotionText);
        sprintf(mChar_MotionText, "ZOOM:  %3.3f", CZoom);
        DrawDebugText(24, 206, mChar_MotionText);
        sprintf(mChar_MotionText, "M_TIME:%d", (u16)(u32)m->motionTime);
        DrawDebugText(24, 214, mChar_MotionText);
    }
}

// Loads the models of a set for all characters.
void mChar_ModelLoad(s16 set) {
    void *data;
    s16 i;
    s16 attr = 0x2AC;
    for (i = 0; i < 6; i++) {
        mChar_CharModels[i][0] = ModelRead3(mChar_ModelFileTbl[i * 12 + set * 3], attr);
        HuCharTexAnimLoad(mChar_CharModels[i][0], 0, i, (mChar_CharDirTbl[i] << 16) | 0xDE);
        Hu3DModelDynamicFree(mChar_CharModels[i][0]);
        mChar_CharModels[i][1] = ModelRead3(mChar_ModelFileTbl[i * 12 + set * 3 + 1], attr);
        HuCharTexAnimLoad(mChar_CharModels[i][1], 1, i, (mChar_CharDirTbl[i] << 16) | 0xDF);
        Hu3DModelDynamicFree(mChar_CharModels[i][1]);
        mChar_CharModels[i][2] = ModelRead3(mChar_ModelFileTbl[i * 12 + set * 3 + 2], attr);
        HuCharTexAnimLoad(mChar_CharModels[i][2], 2, i, (mChar_CharDirTbl[i] << 16) | 0xDF);
        Hu3DModelDynamicFree(mChar_CharModels[i][2]);
        if (mChar_CharMotions[i].current != -1) {
            Hu3DMotionKill(mChar_CharMotions[i].current);
        }
        if (mChar_CharMotions[i].previous != -1) {
            Hu3DMotionKill(mChar_CharMotions[i].previous);
        }
        data = DataReadTemp(mChar_CharDirTbl[i] << 16);
        mChar_CharMotions[i].current = Hu3DMotionCreate(data, 0);
        DataCloseTemp(data);
        mChar_CharMotions[i].previous = -1;
        Hu3DMotionSet(mChar_CharModels[i][0], mChar_CharMotions[i].current);
    }
}

// Loads a motion for all characters.
void mChar_MotionLoad(s16 file) {
    void *data;
    s16 i;

    for (i = 0; i < 6; i++) {
        if (mChar_CharMotions[i].previous != -1) {
            Hu3DMotionKill(mChar_CharMotions[i].previous);
        }
        mChar_CharMotions[i].previous = mChar_CharMotions[i].current;
        data = DataReadTemp((mChar_CharDirTbl[i] << 16) | file);
        mChar_CharMotions[i].current = Hu3DMotionCreate(data, 0);
        DataCloseTemp(data);
    }
    Hu3DMotionShiftSet(mChar_CharModels[mChar_CharNo][mChar_LodNo], mChar_CharMotions[mChar_CharNo].current, 0, 10, 2);
}

// Moves the camera with the controller.
void mChar_CameraMain(omObjData *obj) {
    f32 rx;
    f32 ry;
    f32 spd;
    f32 len;
    f32 s;

    if (HuPadBtn[0] & START_BUTTON) {
        mChar_CameraReset();
    }
    if (HuPadBtn[0] & L_TRIG) {
        CZoom = (HuPadBtn[0] & Z_TRIG) ? CZoom + 30.0f : CZoom + 10.0f;
    }
    if ((HuPadBtn[0] & R_TRIG) && CZoom - 10.0f != 0.0f) {
        CZoom = (HuPadBtn[0] & Z_TRIG) ? CZoom - 30.0f : CZoom - 10.0f;
    }
    rx = mChar_CameraRot.x;
    ry = mChar_CameraRot.y;
    spd = (HuPadBtn[0] & Z_TRIG) ? 5.0f : 2.0f;
    ry += (-HuPadStkX[0] / 30) * spd;
    if (ry >= 360.0f) {
        ry -= 360.0f;
    } else if (ry < 0.0f) {
        ry += 360.0f;
    }
    mChar_CameraRot.y = ry;
    rx += (HuPadStkY[0] / 30) * spd;
    if (rx >= 360.0f) {
        rx -= 360.0f;
    } else if (rx < 0.0f) {
        rx += 360.0f;
    }
    mChar_CameraRot.x = rx;
    CRot.x = (s16)rx;
    CRot.y = (s16)mChar_CameraRot.y;
    spd = (HuPadBtn[0] & Z_TRIG) ? 10.0f : 2.0f;
    if (HuPadBtn[0] & U_JPAD) {
        Center.x += sindf(ry) * sindf(rx) * -spd;
        Center.y += cosdf(rx) * -spd;
        Center.z += cosdf(ry) * sindf(rx) * -spd;
    } else if (HuPadBtn[0] & D_JPAD) {
        Center.x += sindf(ry) * sindf(rx) * spd;
        Center.y += cosdf(rx) * spd;
        Center.z += cosdf(ry) * sindf(rx) * spd;
    } else if (HuPadBtn[0] & L_JPAD) {
        rx = gCameraList->pos.z - Center.z;
        s = -(gCameraList->pos.x - Center.x);
        len = 1.0f / kmc_sqrtf(rx * rx + s * s);
        Center.x += rx * len * spd;
        Center.y += 0.0f;
        Center.z += s * len * spd;
    } else if (HuPadBtn[0] & R_JPAD) {
        rx = -(gCameraList->pos.z - Center.z);
        s = gCameraList->pos.x - Center.x;
        len = 1.0f / kmc_sqrtf(rx * rx + s * s);
        Center.x += rx * len * spd;
        Center.y += 0.0f;
        Center.z += s * len * spd;
    }
}

// Puts the camera back.
void mChar_CameraReset(void) {
    mChar_CameraRot.x = mChar_CameraRot.y = mChar_CameraRot.z = 0.0f;
    CRot.x = CRot.y = CRot.z = 0.0f;
    CZoom = 400.0f;
    Center.x = Center.z = 0.0f;
    Center.y = 64.0f;
    gCameraList->fov = 45.0f;
}

// Fades out when the screen ends.
void mChar_ExitCheck(omObjData *obj) {
    if (mChar_ExitF != 0 || omSysExitReq != 0) {
        InitFadeOut(0, 8);
        obj->func = mChar_Exit;
        HuAudSeqFadeOut(60);
    }
}

// Leaves the overlay.
void mChar_Exit(omObjData *obj) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}
