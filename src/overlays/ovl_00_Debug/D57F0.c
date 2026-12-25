/*
 * The debug menu for overlays and minigames, the first version of overlay 73. Up and down pick a row, left and right a
 * page, A or START selects, R changes the play mode, Z opens the options, B asks whether to clear the saved data. Then
 * every controller picks a character. include/overlays/ovl_73.h describes the same screens.
 * Mario Party 3 has two such menus as well (overlays selmenu and selmenu2).
 */
#include "common.h"
#include "engine/pad.h"
#include "engine/debug.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/sysflag.h"
#include "game/gamework_data.h"
#include "game/coaster.h"

#define PAGES_MAX 7
#define ROWS 10

/* input of a controller in this overlay: a new press, or a direction that repeats while it is held */
#define INPUT_UP 1
#define INPUT_DOWN 2
#define INPUT_LEFT 4
#define INPUT_RIGHT 8
#define INPUT_OK 0x10     /* A */
#define INPUT_CANCEL 0x20 /* B */
#define INPUT_OPTION 0x40 /* Z */
#define INPUT_START 0x80

/* a direction that is held for 15 frames counts as a new press every third frame */
#define REPEAT_INPUT(input)                            \
        if (selMenu2_RepeatDir[i] & (input)) {     \
            selMenu2_RepeatTimer[i]++;               \
            if (selMenu2_RepeatTimer[i] >= 16) {     \
                selMenu2_RepeatTimer[i] = 15;        \
            }                                          \
        } else {                                       \
            selMenu2_RepeatTimer[i] = 0;             \
        }                                              \
        if (selMenu2_RepeatDir[i] != (input)) {    \
            selMenu2_RepeatWait[i] = 0;             \
            selMenu2_RepeatTimer[i] = 0;             \
        }                                              \
        selMenu2_RepeatDir[i] = (input);           \
        if (selMenu2_RepeatTimer[i] == 15) {         \
            if (selMenu2_RepeatWait[i] == 0) {      \
                selMenu2_Input[i] |= (input);  \
                selMenu2_RepeatWait[i] = 2;         \
            } else {                                   \
                selMenu2_RepeatWait[i]--;           \
            }                                          \
        }

typedef struct UnkDebug0 {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    f32 unk10;
    char pad[4];
} UnkDebug0; /* sizeof 0x18 */

typedef struct UnkDebug1 {
    char pad[3];
    u8 flags;
    char unk4[0xBC];
} UnkDebug1;

typedef struct GroupPattern {
    u8 groups[4];
    u8 unk_04[4];
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
    s16 unk_0C;
} GroupPattern;

typedef struct SelmenuSe {
    s16 seNo;
    s16 vol;
} SelmenuSe;

typedef struct DebugOverlayData {
    u8 state; // 0 can be selected, 1 empty entry, others can't be started
    u8 overlayID;
    u16 unk2;
    u32 ovl;
    u16 unk8;
    char *name;
} DebugOverlayData; /* sizeof 0x10 */

typedef struct ComCharPick {
    u8 freeChar[8]; // characters that nobody has taken
    u16 comPlayer[4]; // players of the computer
} ComCharPick;

typedef struct SelmenuItem {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ char *fmt;
} SelmenuItem; /* sizeof 0x10 */

extern char *selMenu2_CharNames[]; // names of the characters
extern s16 selMenuExplainF; // the debug menu shows the explanation before the minigame
extern GW_PLAYER debug_gPlayers[4];
extern u8 selMenu2_Input[]; // what the players have pressed
extern u16 selMenu2_CursorSlot; // the cursor
extern s16 selMenu2_CharModels[]; // models of the characters
extern s16 selMenu2_IdleMotions[]; // motions of the characters
extern s16 selMenu2_ReadyMotions[]; // motions after the choice
extern s8 selMenu2_PrevStickX[4]; // stick in the last frame
extern s8 selMenu2_PrevStickY[4]; // stick in the last frame
extern u8 selMenu2_StartF; // the minigame starts
extern s16 selMenu2_BackSprId; // picture of the background
extern s16 selMenu2_CursorSprId; // picture of the cursor
extern s16 selMenu2_SparkleSprId; // picture of the sparkles
extern s16 selMenu2_SparkleSlots[]; // the sparkles
extern u16 selMenu2_RepeatDir[]; // direction that is held
extern u16 selMenu2_RepeatTimer[]; // frames until it counts again
extern u16 selMenu2_RepeatWait[]; // frames until the next repeat
extern s16 selMenu2_Category; // page of the menu
extern s16 selMenu2_Game; // row of the menu
extern s16 selMenu2_CategoryCursor[]; // row on each page
extern u8 selMenu2_CharUsedF[]; // which characters are taken
extern s16 selMenu2_InitCharNo[]; // character of each player at the start
extern f32 selMenu2_CharAngle[]; // angle of each character
extern u8 selMenu2_ReadyF[]; // which players have chosen
extern DebugOverlayData debug_ovl_table[];
extern GroupPattern debug_unkTable[4];
extern SelmenuSe selMenu2_SoundTbl[]; // sounds of the menu
extern s32 selMenu2_TitleRise; // how high the title has come
extern s32 selMenu2_SparkleNum; // number of sparkles
extern s32 selMenu2_SparkleWait; // frames until the next sparkle
extern u8 selMenuMode; // mode of the debug menu: 0 game, 1 board, 2 quest
extern u16 selMenu2_TextColors[][2]; // colors of the text
extern s32 selMenu2_ModeNames[]; // names of the modes
extern u8 selMenu2_CharSelectF; // the characters are chosen
extern s16 selMenu2_SetupRow; // row in the setup of the players
extern s16 selMenu2_SetupPlayer; // player in the setup
extern s16 selMenu2_SetupEditF; // a value is changed
extern SelmenuItem selMenu2_SetupRows[]; // rows of the setup of the players
extern char *selMenu2_ControlNames[]; // who plays: person or computer
extern char *selMenu2_LevelNames[]; // names of the levels
extern char *selMenu2_QuestLevelNames[]; // names of the levels of the coaster

void selMenu2_ApplyPlayerSetup(void);
void selMenu2_UpdateGameList(omObjData*);
void selMenu2_DrawShadowText(u16, u16, char*, u16, u16);
void selMenu2_SetDefaultGroups(void);
void selMenu2_UpdateCharSelect(omObjData *obj);
void selMenu2_SetCamera(f32 zoom, f32 centerX, f32 centerY, f32 centerZ, f32 rotX, f32 rotY, f32 rotZ);
void selMenu2_Init(omObjData *obj);
void selMenu2_UpdateInput(omObjData *obj);
void selMenu2_MoveCategory(s32);
void selMenu2_UpdateSaveClear(omObjData *obj);
void selMenu2_StartCharSelect(omObjData *obj);
void selMenu2_PlaySound(u16 no);
void selMenu2_MoveGameCursor(s16 step);
void selMenu2_UpdatePlayerSetup(omObjData *obj);
void selMenu2_UpdateTitleAnim(omObjData *obj);
void selMenu2_ShuffleGroups(void);
void selMenu2_ShufflePads(void);

// Entry of the debug menu.
void selMenu2_OverlayMain(void) {
    omObjData *obj;
    s32 sprite;
    s32 i;

    selMenu2_StartF = 0;
    _SetFlag(FLAG_DEBUG_MENU);
    GwSystem.show_minigame_explanations = 0;
    if (omPrevOvlMain < 0x47) {
        /* the coins of the minigame go to the players */
        for (i = 0; i < 4; i++) {
            s16 totalCoins = gPlayers[i].coins + gPlayers[i].coins_mg;
            gPlayers[i].coins = totalCoins;
            if (totalCoins > 999) {
                gPlayers[i].coins = 999;
            }
            if (gPlayers[i].coins < 0) {
                gPlayers[i].coins = 0;
            }
            gPlayers[i].coins_mg = 0;
        }
    }

    omInitObjMan(0x32, 0);
    selMenu2_SetCamera(2300.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x80, 0x80, 0x80);
    HmfLightColorSet(1, 0x60, 0x60, 0x10);
    HmfLightDirSet(1, 100.0f, -100.0f, 100.0f);
    omAddObj(0x7FDA, 0, 0, -1, omOutView);
    omAddObj(0, 0, 0, -1, selMenu2_UpdateInput);
    omAddObj(1, 0, 0, -1, selMenu2_Init);
    omMakeGroup(0, 0x20);
    obj = omAddObj(0xA, 1, 0x50, -1, NULL);

    for (i = 0; i < 6; i++) {
        s16 model = ModelRead3(CharFileNoTbl[i].motionDir | CharFileNoTbl[i].model[0], 0x69D);
        selMenu2_CharModels[i] = model;
        HmfModelData[model].motionAttr |= 2;

        MotionRead(obj, 0, CharFileNoTbl[i].motionDir);
        selMenu2_IdleMotions[i] = obj->motion[0];

        MotionRead(obj, 1, CharFileNoTbl[i].motionDir | 0x4F);
        selMenu2_ReadyMotions[i] = obj->motion[1];
    }

    omDelObj(obj);

    for (i = 0; i < 4; i++) {
        selMenu2_PrevStickY[i] = 0;
        selMenu2_PrevStickX[i] = 0;
    }

    selMenu2_BackSprId = espFileLoad(0x3A000D);
    espFilePaletteScale(selMenu2_BackSprId, 0.3f, 0.3f, 0.3f);

    for (i = 0; i < 0x23; i++) {
        sprite = InitEspriteSlot(selMenu2_BackSprId, i % 6, 1);
        espDispOn(sprite);
        espPriSet(sprite, 0xFFFF);
        espAttrSet(sprite, 0x4000);
        espTPLvlSet(sprite, 255);
        espPosSet(sprite, ((i % 7) * 0x30), ((i / 7) * 0x30));
    }

    selMenu2_CursorSprId = espFileLoad(0xE);
    selMenu2_CursorSlot = InitEspriteSlot(selMenu2_CursorSprId, 0, 1);
    espDispOn(selMenu2_CursorSlot);
    espPosSet(selMenu2_CursorSlot, 0x80, 0x80);
    espScaleSet(selMenu2_CursorSlot, 0.25f, 0.25f);

    for (i = 0; i < 0x28; i++) {
        selMenu2_SparkleSlots[i] = -1;
    }

    selMenu2_SparkleSprId = espFileLoad(0x14);

    for (i = 0; i < 4; i++) {
        selMenu2_RepeatTimer[i] = 0;
        selMenu2_RepeatWait[i] = 0;
        selMenu2_RepeatDir[i] = 0;
    }

    InitFadeIn(255, 16);
    PlayMusic(rand8() & 7);
}

// Sets the camera.
void selMenu2_SetCamera(f32 zoom, f32 centerX, f32 centerY, f32 centerZ, f32 rotX, f32 rotY, f32 rotZ) {
    omCameraInit(1);
    CZoom = zoom;
    CRot.x = centerX;
    CRot.y = centerY;
    CRot.z = centerZ;
    Center.x = rotX;
    Center.y = rotY;
    Center.z = rotZ;
}

/* reads the controllers, always running */
void selMenu2_UpdateInput(omObjData *obj) {
    s32 i;
    s32 t;
    s8 x;
    s8 y;

    for (i = 0; i < 4; i++) {
        selMenu2_Input[i] = 0;
        if (!HuGetPadInserted(i) || WipeStatGet() == 1) {
            continue;
        }
        x = HuPadStkX[i];
        y = HuPadStkY[i];
        if (HuPadBtnDown[i] & (U_JPAD | U_CBUTTONS)) {
            selMenu2_Input[i] |= INPUT_UP;
        }
        if (HuPadBtnDown[i] & (D_JPAD | D_CBUTTONS)) {
            selMenu2_Input[i] |= INPUT_DOWN;
        }
        if (HuPadBtnDown[i] & (L_JPAD | L_CBUTTONS)) {
            selMenu2_Input[i] |= INPUT_LEFT;
        }
        if (HuPadBtnDown[i] & (R_JPAD | R_CBUTTONS)) {
            selMenu2_Input[i] |= INPUT_RIGHT;
        }
        if (y < -10) {
            t = selMenu2_PrevStickY[i];
            if (t < 0) {
                t = -t;
            }
            if (t < 10) {
                selMenu2_Input[i] |= INPUT_DOWN;
            }
        }
        if (y > 10) {
            t = selMenu2_PrevStickY[i];
            if (t < 0) {
                t = -t;
            }
            if (t < 10) {
                selMenu2_Input[i] |= INPUT_UP;
            }
        }
        if (x < -10) {
            t = selMenu2_PrevStickX[i];
            if (t < 0) {
                t = -t;
            }
            if (t < 10) {
                selMenu2_Input[i] |= INPUT_LEFT;
            }
        }
        if (x > 10) {
            t = selMenu2_PrevStickX[i];
            if (t < 0) {
                t = -t;
            }
            if (t < 10) {
                selMenu2_Input[i] |= INPUT_RIGHT;
            }
        }
        selMenu2_PrevStickX[i] = x;
        selMenu2_PrevStickY[i] = y;
        if (HuPadBtnDown[i] & Z_TRIG) {
            selMenu2_Input[i] |= INPUT_OPTION;
        }
        if ((HuPadBtn[i] & (U_JPAD | U_CBUTTONS)) || y > 10) {
            REPEAT_INPUT(INPUT_UP);
        } else if ((HuPadBtn[i] & (D_JPAD | D_CBUTTONS)) || y < -10) {
            REPEAT_INPUT(INPUT_DOWN);
        } else if ((HuPadBtn[i] & (L_JPAD | L_CBUTTONS)) || x < -10) {
            REPEAT_INPUT(INPUT_LEFT);
        } else if ((HuPadBtn[i] & (R_JPAD | R_CBUTTONS)) || x > 10) {
            REPEAT_INPUT(INPUT_RIGHT);
        } else {
            selMenu2_RepeatTimer[i] = 0;
        }
        if (HuPadBtnDown[i] & A_BUTTON) {
            selMenu2_Input[i] |= INPUT_OK;
        }
        if (HuPadBtnDown[i] & B_BUTTON) {
            selMenu2_Input[i] |= INPUT_CANCEL;
        }
        if (HuPadBtnDown[i] & START_BUTTON) {
            selMenu2_Input[i] |= INPUT_START;
        }
        if ((HuPadBtn[i] & (L_TRIG | R_TRIG)) == 0x30) {
            omOvlReturnEx(0);
            return;
        }
    }
}

// Prepares the menu.
void selMenu2_Init(omObjData *obj) {
    s32 i, j;

    for (i = 0; i < 6; i++) {
        selMenu2_CharUsedF[i] = 0;
    }

    for (i = 0; i < 4; i++) {
        gPlayers[i].character = i;
        selMenu2_InitCharNo[i] = i;
        selMenu2_ReadyF[i] = 0;
        selMenu2_CharAngle[i] = 0.0f;
    }

    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) != 0) {
            selMenu2_CharUsedF[i] = 1;
        }
    }

    selMenu2_Category = -1;

    for (i = 0; i < PAGES_MAX; i++, j = 0) {
        for (j = 0; j < ROWS; j++) {
            if (debug_ovl_table[i * ROWS + j].state != 1) {
                break;
            }
        }

        if (j == ROWS) {
            selMenu2_CategoryCursor[i] = -1;
        } else {
            selMenu2_CategoryCursor[i] = j;
        }
    }

    selMenu2_MoveCategory(1);

    if (omPrevOvlMain != 999) {
        for (i = 0; i < PAGES_MAX * ROWS; i++) {
            if (debug_ovl_table[i].ovl == omPrevOvlMain) {
                selMenu2_Category = i / ROWS;
                selMenu2_Game = i % ROWS;
                selMenu2_CategoryCursor[selMenu2_Category] = selMenu2_Game;
            }
        }
    }

    for (i = 0; i < 4; i++) {
        debug_gPlayers[i] = gPlayers[i];
    }

    selMenu2_SetDefaultGroups();
    obj->func = selMenu2_UpdateGameList;
}

// Text that the tables of this overlay point to
const char selMenu2_GameName_198_MCHAR[] = "198*MCHAR";
const char selMenu2_Str_197[] = "197:";
const char selMenu2_GameName_196_MINIGAME_LAND[] = "196:MINIGAME LAND";
const char selMenu2_GameName_195_TITLE[] = "195:TITLE";
const char selMenu2_GameName_194_MAGIC[] = "194:MAGIC";
const char selMenu2_GameName_193_ENTRANCE[] = "193:ENTRANCE";
const char selMenu2_GameName_192_DOKAN[] = "192:DOKAN";
const char selMenu2_GameName_191_MB06[] = "191:MB06";
const char selMenu2_GameName_190_MB05[] = "190:MB05";
const char selMenu2_GameName_189_MB04[] = "189:MB04";
const char selMenu2_GameName_188_MB03[] = "188:MB03";
const char selMenu2_GameName_187_MB02[] = "187:MB02";
const char selMenu2_GameName_186_MB01[] = "186:MB01";
const char selMenu2_GameName_185_MB_END_RESULT[] = "185:MB END RESULT";
const char selMenu2_GameName_184_MB_KOOPA[] = "184:MB KOOPA";
const char selMenu2_GameName_183_MB_FINAL[] = "183:MB FINAL";
const char selMenu2_GameName_182_MB_ENDING_2_3_5_6[] = "182:MB ENDING 2 (3,5,6)";
const char selMenu2_GameName_181_MB_ENDING_1_2_4[] = "181:MB ENDING   (1,2,4)";
const char selMenu2_GameName_180_MB_OPENING[] = "180:MB OPENING";
const char selMenu2_GameName_163_OTAKARA_DIVING[] = "163:OTAKARA DIVING";
const char selMenu2_GameName_153_STEP_ONPU[] = "153:STEP ONPU";
const char selMenu2_GameName_137_HARAHARA_IKADA_KUDARI[] = "137:HARAHARA IKADA KUDARI";
const char selMenu2_GameName_131_TSUNAHIKI_DANGEROUS[] = "131:TSUNAHIKI DANGEROUS";
const char selMenu2_GameName_127_FUREFURE_LUCKY_COIN[] = "127:FUREFURE LUCKY COIN";
const char selMenu2_GameName_110_WAKUWAKU_AMIDA_DOKAN[] = "110:WAKUWAKU AMIDA DOKAN";
const char selMenu2_Str_Empty[] = "";
const char selMenu2_GameName_199_DUMP[] = "199:DUMP";
const char selMenu2_GameName_179_OTAKARA_SUBMARINE[] = "179:OTAKARA SUBMARINE";
const char selMenu2_GameName_178_TATAITE_KOWASE[] = "178:TATAITE KOWASE";
const char selMenu2_GameName_177_BUKUBUKU_SUBMARINE[] = "177:BUKUBUKU SUBMARINE";
const char selMenu2_GameName_176_KOOPA_DAIBAKUHATSU[] = "176:KOOPA DAIBAKUHATSU";
const char selMenu2_GameName_175_ARIJIGOKU_DANGEROUS[] = "175:ARIJIGOKU DANGEROUS";
const char selMenu2_GameName_174_PANEL_CHANGE[] = "174:PANEL CHANGE";
const char selMenu2_GameName_173_FURAFURA_RECORD[] = "173:FURAFURA RECORD";
const char selMenu2_GameName_172_NOKOGIRI_GIKOGIKO[] = "172:NOKOGIRI GIKOGIKO";
const char selMenu2_GameName_171_DUEL_KOOPA_LAND[] = "171:DUEL:KOOPA LAND";
const char selMenu2_GameName_170_DUEL_MYSTERY_LAND[] = "170:DUEL:MYSTERY LAND";
const char selMenu2_GameName_169_DUEL_SPACE_LAND[] = "169:DUEL:SPACE LAND";
const char selMenu2_GameName_168_DUEL_HORROR_LAND[] = "168:DUEL:HORROR LAND";
const char selMenu2_GameName_167_DUEL_PIRATES_LAND[] = "167:DUEL:PIRATES LAND";
const char selMenu2_GameName_166_DUEL_WESTERN_LAND[] = "166:DUEL:WESTERN LAND";
const char selMenu2_GameName_165_CHANCE_TIME[] = "165:CHANCE TIME";
const char selMenu2_GameName_164_GURUGURU_TRIAL[] = "164:GURUGURU TRIAL";
const char selMenu2_GameName_162_INEMURI_WANWAN[] = "162:INEMURI WANWAN";
const char selMenu2_GameName_161_HATAAGE_HEIHO[] = "161:HATAAGE HEIHO";
const char selMenu2_GameName_160_THROTTLE_RACING[] = "160:THROTTLE RACING";
const char selMenu2_GameName_159_HYUDORO_YASHIKI[] = "159:HYUDORO YASHIKI";
const char selMenu2_GameName_158_IROIRO_DASH[] = "158:IROIRO DASH";
const char selMenu2_GameName_157_FRUIT11[] = "157:FRUIT11";
const char selMenu2_GameName_156_NOKONOKO_KOROKORO[] = "156:NOKONOKO KOROKORO";
const char selMenu2_GameName_154_PUKAPUKA_ISLAND[] = "154:PUKAPUKA ISLAND";
const char selMenu2_GameName_152_NOKKARE_BALL[] = "152:NOKKARE BALL";
const char selMenu2_GameName_151_HIP_DE_DON[] = "151:HIP DE DON!";
const char selMenu2_GameName_150_AOZORA_PLATE_RACE[] = "150:AOZORA PLATE RACE";
const char selMenu2_GameName_149_NOBOTTE_MAST[] = "149:NOBOTTE MAST";
const char selMenu2_GameName_148_COUNT_1_2_3[] = "148:COUNT 1-2-3";
const char selMenu2_GameName_147_ZENMAI_HEIHO_RACE[] = "147:ZENMAI HEIHO RACE";
const char selMenu2_GameName_146_5KINOPIO_BLOCK[] = "146:5KINOPIO BLOCK";
const char selMenu2_GameName_145_HAKKUTSU_HASSURU[] = "145:HAKKUTSU! HASSURU!!";
const char selMenu2_GameName_143_DOKKAN_SENSHA[] = "143:DOKKAN SENSHA";
const char selMenu2_GameName_142_MINNA_HIPPARE[] = "142:MINNA HIPPARE!";
const char selMenu2_GameName_141_ATSUMETE_KURUMA_DE_COIN[] = "141:ATSUMETE KURUMA DE COIN";
const char selMenu2_GameName_138_MUKADE_GO_GO[] = "138:MUKADE GO!GO!";
const char selMenu2_GameName_136_CAKE_FACTORY[] = "136:CAKE FACTORY";
const char selMenu2_GameName_135_SPEED_HOCKEY[] = "135:SPEED HOCKEY";
const char selMenu2_GameName_134_FLYING_RACE[] = "134:FLYING RACE";
const char selMenu2_GameName_132_DOUBLE_KOOPA_HUUSEN[] = "132:DOUBLE KOOPA HUUSEN";
const char selMenu2_GameName_130_TRUCK_RACE[] = "130:TRUCK RACE";
const char selMenu2_GameName_129_SLIDER_BOBSLEIGH[] = "129:SLIDER BOBSLEIGH";
const char selMenu2_GameName_128_KINOPIO_ONGAKU_TAI[] = "128:KINOPIO ONGAKU TAI";
const char selMenu2_GameName_126_MATOATE_SHOT[] = "126:MATOATE! SHOT!!";
const char selMenu2_GameName_124_YOCHIYOCHI_PENGUIN_RELAY[] = "124:YOCHIYOCHI PENGUIN RELAY";
const char selMenu2_GameName_123_KURAYAMI_HAMMER[] = "123:KURAYAMI HAMMER";
const char selMenu2_GameName_122_MAWASHITE_ROLLER[] = "122:MAWASHITE ROLLER";
const char selMenu2_GameName_120_ATTIMUKE_KOTTI[] = "120:ATTIMUKE! KOTTI!!";
const char selMenu2_GameName_119_BOMHEI_THROWING[] = "119:BOMHEI THROWING";
const char selMenu2_GameName_118_OSHIETE_STEP[] = "118:OSHIETE STEP";
const char selMenu2_GameName_117_MOTTO_KUREKURE_CRANE[] = "117:MOTTO KUREKURE CRANE";
const char selMenu2_GameName_115_OTTOTTO_RAINBOW[] = "115:OTTOTTO! RAINBOW";
const char selMenu2_GameName_114_BOWLING_GO_GO[] = "114:BOWLING GO!GO!";
const char selMenu2_GameName_113_ISOGE_BOMHEI_WATASHI[] = "113:ISOGE! BOMHEI WATASHI";
const char selMenu2_GameName_112_NAWANAWA_PYONPYON[] = "112:NAWANAWA PYONPYON";
const char selMenu2_GameName_111_CHARACTER_RACE[] = "111:CHARACTER RACE";
const char selMenu2_GameName_109_OTOSHITE_ITADAKI_KINOKO[] = "109:OTOSHITE ITADAKI KINOKO";
const char selMenu2_GameName_108_BUTSUKARE_BALLOON_CAR[] = "108:BUTSUKARE BALLOON CAR";
const char selMenu2_GameName_107_PUNCH_DE_ATTACK[] = "107:PUNCH DE ATTACK";
const char selMenu2_GameName_106_GAPPORI_YOKODORI_KINOKO[] = "106:GAPPORI YOKODORI KINOKO";
const char selMenu2_GameName_105_TATAITE_HAMMER[] = "105:TATAITE HAMMER";
const char selMenu2_GameName_104_KIKANSHA_TOMARE[] = "104:KIKANSHA TOMARE";
const char selMenu2_GameName_103_SHUTTLE_HAMMER[] = "103:SHUTTLE HAMMER";
const char selMenu2_GameName_102_TERESA_MEKURI[] = "102:TERESA MEKURI";
const char selMenu2_GameName_101_TARUTARU_GOROGORO[] = "101:TARUTARU GOROGORO";
const char selMenu2_GameName_100_KOOPA_SLOT[] = "100:KOOPA SLOT";
const char selMenu2_Str_PADN_d[] = "PADN:%d";
const char selMenu2_Str_COIN_d[] = "COIN:%d";
const char selMenu2_Str_DIF_s[] = "DIF :%s";
const char selMenu2_Str_GRP_d[] = "GRP :%d";
const char selMenu2_Str_PAD_d_s[] = "PAD%d:%s";
const char selMenu2_Str_PLAYER_d[] = ">PLAYER%d";
const char selMenu2_Str_COM[] = "COM";
const char selMenu2_Str_HUMAN[] = "HUMAN";
const char selMenu2_Str_VERYHARD[] = "VERYHARD";
const char selMenu2_Str_HARD[] = "HARD";
const char selMenu2_Str_NORMAL[] = "NORMAL";
const char selMenu2_Str_EASY[] = "EASY";
const char selMenu2_Str_DONKEY[] = "DONKEY";
const char selMenu2_Str_WARIO[] = "WARIO";
const char selMenu2_Str_YOSI[] = "YOSI";
const char selMenu2_Str_PEACH[] = "PEACH";
const char selMenu2_Str_LUIGI[] = "LUIGI";
const char selMenu2_Str_MARIO[] = "MARIO";
const char selMenu2_Str_QUEST[] = "QUEST";
const char selMenu2_Str_BOARD[] = "BOARD";
const char selMenu2_Str_GAME[] = "GAME";

// The list of overlays.
void selMenu2_UpdateGameList(omObjData *obj) {
    u16 *colors;
    DebugOverlayData *ovl;
    s32 i;
    s32 x;

    rand8();
    ovl = &debug_ovl_table[selMenu2_Category * ROWS];
    for (i = 0; i < ROWS; i++, ovl++) {
        sprintf(omDbgStrBuf, ovl->name);
        x = strlen(omDbgStrBuf); // Unused in the game: the length
        x = 0x40;
        colors = (debug_ovl_table[(selMenu2_Category * ROWS) + i].state == 0) ? selMenu2_TextColors[0] : selMenu2_TextColors[1];
        if (selMenu2_Game == i) {
            selMenu2_DrawShadowText(x, (i + 0xA) * 9, omDbgStrBuf, colors[1], colors[0]);
        } else {
            selMenu2_DrawShadowText(x, (i + 0xA) * 9, omDbgStrBuf, colors[0], 0);
        }
    }

    sprintf(omDbgStrBuf, "PAGE:%d/%d", selMenu2_Category + 1, PAGES_MAX);
    selMenu2_DrawShadowText(0x80, 0x40, omDbgStrBuf, 0xF, 7);
    sprintf(omDbgStrBuf, "MODE:%s", selMenu2_ModeNames[selMenuMode]);
    selMenu2_DrawShadowText(0x80, 0x48, omDbgStrBuf, 0xE, 6);
    espPosSet(selMenu2_CursorSlot, 0x3C, (((selMenu2_Game + 0xB) * 9) - 1));
    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) != 0) {
            if ((selMenu2_Input[i] & (INPUT_OK | INPUT_START)) && (debug_ovl_table[(selMenu2_Category * ROWS) + selMenu2_Game].state == 0)) {
                if (selMenu2_CharSelectF == 0) {
                    omAddObj(2, 0, 0, -1, selMenu2_StartCharSelect);
                    selMenu2_CharSelectF = 1;
                    espDispOff(selMenu2_CursorSlot);
                    obj->func = selMenu2_UpdateTitleAnim;
                    selMenu2_PlaySound(1);
                }
            } else {
                if (selMenu2_Input[i] & INPUT_UP) {
                    selMenu2_MoveGameCursor(-1);
                    selMenu2_SetDefaultGroups();
                    selMenu2_PlaySound(0);
                } else if (selMenu2_Input[i] & INPUT_DOWN) {
                    selMenu2_MoveGameCursor(1);
                    selMenu2_SetDefaultGroups();
                    selMenu2_PlaySound(0);
                } else {
                    if (selMenu2_Input[i] & INPUT_LEFT) {
                        selMenu2_MoveCategory(-1);
                        selMenu2_SetDefaultGroups();
                        selMenu2_PlaySound(4);
                    } else if (selMenu2_Input[i] & INPUT_RIGHT) {
                        selMenu2_MoveCategory(1);
                        selMenu2_SetDefaultGroups();
                        selMenu2_PlaySound(4);
                    } else {
                        if (selMenu2_Input[i] & INPUT_OPTION) {
                            selMenu2_SetupRow = 0;
                            selMenu2_SetupPlayer = 0;
                            selMenu2_SetupEditF = 0;
                            obj->func = selMenu2_UpdatePlayerSetup;
                        } else if (HuPadBtnDown[i] & R_TRIG) {
                            if (++selMenuMode >= 3) {
                                selMenuMode = 0;
                            }
                        } else {
                            if (selMenu2_Input[i] & INPUT_CANCEL) {
                                espDispOff(selMenu2_CursorSlot);
                                obj->func = selMenu2_UpdateSaveClear;
                            }
                        }
                    }
                }
            }
        }
    }
}

// Asks whether to clear the saved data.
void selMenu2_UpdateSaveClear(omObjData *obj) {
    s32 i;

    rand8();
    sprintf(omDbgStrBuf, "SAVE DATA CLEAR?");
    selMenu2_DrawShadowText(0x60, 0x58, omDbgStrBuf, 0xE, 6);
    sprintf(omDbgStrBuf, "A: OK");
    selMenu2_DrawShadowText(0x70, 0x68, omDbgStrBuf, 0xD, 5);
    sprintf(omDbgStrBuf, "B: NO");
    selMenu2_DrawShadowText(0x70, 0x70, omDbgStrBuf, 0xD, 5);
    for (i = 0; i < MAX_PLAYERS; i++) {
        if (HuGetPadInserted(i) == 0) {
            continue;
        }

        if (selMenu2_Input[i] & INPUT_CANCEL) {
            espDispOn(selMenu2_CursorSlot);
            obj->func = selMenu2_UpdateGameList;
            continue;
        }

        if (selMenu2_Input[i] & INPUT_OK) {
            GWInit();
            MBSaveCommonWrite();
            espDispOn(selMenu2_CursorSlot);
            GWInitSaveData();
            MBSaveSettingsWrite();
            MBSaveBoardWrite();
            for (i = 0; i < MAX_PLAYERS; i++) {
                debug_gPlayers[i] = gPlayers[i];
            }
            selMenu2_SetDefaultGroups();
            obj->func = selMenu2_UpdateGameList;
        }
    }
}

// The page with the options.
void selMenu2_UpdatePlayerSetup(omObjData *obj) {
    SelmenuItem *item;
    s32 i;
    s32 j;
    u16 *pal;
    s32 x;
    s32 line;
    s32 y;

    rand8();
    sprintf(omDbgStrBuf, "* OPTION *");
    selMenu2_DrawShadowText(0x70, 0x40, omDbgStrBuf, 0xF, 7);
    for (i = 0; i < 5; i++) {
        item = selMenu2_SetupRows;
        if (i == 4) {
            if (selMenuMode == 2) {
                sprintf(omDbgStrBuf, "QUESTLVL:%s", selMenu2_QuestLevelNames[coasterWork.difficulty]);
            } else {
                sprintf(omDbgStrBuf, "MAP:%d", GwSystem.current_board_index);
            }
            pal = selMenu2_TextColors[0];
            if (i == selMenu2_SetupPlayer) {
                selMenu2_DrawShadowText(0x80, 0x50, omDbgStrBuf, pal[1], pal[0]);
            } else {
                selMenu2_DrawShadowText(0x80, 0x50, omDbgStrBuf, pal[0], 0);
            }
        } else {
            for (j = 0; j < 6; j++, item++) {
                x = (i % 2) * 144 + 40;
                y = ((i / 2) * 7 + (line = j + 12)) * 8;
                switch (j) {
                    case 0:
                        sprintf(omDbgStrBuf, item->fmt, i);
                        break;
                    case 1:
                        sprintf(omDbgStrBuf, item->fmt, debug_gPlayers[i].port, selMenu2_ControlNames[debug_gPlayers[i].flags & PLAYER_IS_CPU]);
                        break;
                    case 2:
                        sprintf(omDbgStrBuf, item->fmt, debug_gPlayers[i].group);
                        break;
                    case 3:
                        sprintf(omDbgStrBuf, item->fmt, selMenu2_LevelNames[debug_gPlayers[i].cpu_difficulty]);
                        break;
                    case 4:
                        sprintf(omDbgStrBuf, item->fmt, debug_gPlayers[i].coins);
                        break;
                    case 5:
                        sprintf(omDbgStrBuf, item->fmt, debug_gPlayers[i].port);
                        break;
                }
                switch (selMenu2_SetupEditF) {
                    case 0:
                        if (j == 0) {
                            pal = selMenu2_TextColors[0];
                            if (i == selMenu2_SetupPlayer) {
                                selMenu2_DrawShadowText(x, y, omDbgStrBuf, pal[1], pal[0]);
                            } else {
                                selMenu2_DrawShadowText(x, y, omDbgStrBuf, pal[0], 0);
                            }
                        } else {
                            pal = selMenu2_TextColors[1];
                            selMenu2_DrawShadowText(x, y, omDbgStrBuf, pal[0], 0);
                        }
                        break;
                    case 1:
                        if (i == selMenu2_SetupPlayer) {
                            pal = selMenu2_TextColors[0];
                            if (j == selMenu2_SetupRow) {
                                selMenu2_DrawShadowText(x, y, omDbgStrBuf, pal[1], pal[0]);
                            } else {
                                selMenu2_DrawShadowText(x, y, omDbgStrBuf, pal[0], 0);
                            }
                        } else {
                            pal = selMenu2_TextColors[1];
                            selMenu2_DrawShadowText(x, y, omDbgStrBuf, pal[0], 0);
                        }
                        break;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) && (selMenu2_Input[i] & INPUT_OPTION)) {
            obj->func = selMenu2_UpdateGameList;
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        if (!HuGetPadInserted(i)) {
            continue;
        }
        switch (selMenu2_SetupEditF) {
            case 0:
                if (selMenu2_SetupPlayer < 2 && (selMenu2_Input[i] & INPUT_UP)) {
                    selMenu2_SetupPlayer = 4;
                } else if (selMenu2_SetupPlayer == 4 && (selMenu2_Input[i] & INPUT_DOWN)) {
                    selMenu2_SetupPlayer = 0;
                } else if (selMenu2_SetupPlayer == 4 && (selMenu2_Input[i] & INPUT_LEFT)) {
                    if (selMenuMode != 2) {
                        if (--GwSystem.current_board_index < 0) {
                            GwSystem.current_board_index = 5;
                        }
                    } else {
                        if (--coasterWork.difficulty < 0) {
                            coasterWork.difficulty = 2;
                        }
                    }
                } else if (selMenu2_SetupPlayer == 4 && (selMenu2_Input[i] & INPUT_RIGHT)) {
                    if (selMenuMode != 2) {
                        if (++GwSystem.current_board_index >= 6) {
                            GwSystem.current_board_index = 0;
                        }
                    } else {
                        if (++coasterWork.difficulty >= 3) {
                            coasterWork.difficulty = 0;
                        }
                    }
                } else if (selMenu2_SetupPlayer != 4) {
                    if (selMenu2_Input[i] & (INPUT_LEFT | INPUT_RIGHT)) {
                        selMenu2_SetupPlayer ^= 1;
                    } else if (selMenu2_Input[i] & (INPUT_UP | INPUT_DOWN)) {
                        selMenu2_SetupPlayer ^= 2;
                    }
                    if (selMenu2_Input[i] & INPUT_CANCEL) {
                        obj->func = selMenu2_UpdateGameList;
                        return;
                    }
                    if (selMenu2_Input[i] & INPUT_OK) {
                        selMenu2_SetupEditF = 1;
                        return;
                    }
                    if (selMenu2_Input[i] & INPUT_START) {
                        selMenu2_ShuffleGroups();
                        selMenu2_ShufflePads();
                    }
                }
                break;
            case 1:
                if (selMenu2_Input[i] & INPUT_UP) {
                    if (--selMenu2_SetupRow < 0) {
                        selMenu2_SetupRow = 5;
                    }
                } else if (selMenu2_Input[i] & INPUT_DOWN) {
                    if (++selMenu2_SetupRow >= 6) {
                        selMenu2_SetupRow = 0;
                    }
                }
                if (selMenu2_Input[i] & INPUT_RIGHT) {
                    switch (selMenu2_SetupRow) {
                        case 0:
                            break;
                        case 1:
                            debug_gPlayers[selMenu2_SetupPlayer].flags ^= 1;
                            break;
                        case 2:
                            if (++debug_gPlayers[selMenu2_SetupPlayer].group >= 4) {
                                debug_gPlayers[selMenu2_SetupPlayer].group = 0;
                            }
                            break;
                        case 3:
                            if (++debug_gPlayers[selMenu2_SetupPlayer].cpu_difficulty >= 4) {
                                debug_gPlayers[selMenu2_SetupPlayer].cpu_difficulty = 0;
                            }
                            break;
                        case 4:
                            if (++debug_gPlayers[selMenu2_SetupPlayer].coins >= 1000) {
                                debug_gPlayers[selMenu2_SetupPlayer].coins = 0;
                            }
                            break;
                        case 5:
                            if (++debug_gPlayers[selMenu2_SetupPlayer].port == 4) {
                                debug_gPlayers[selMenu2_SetupPlayer].port = 0;
                            }
                            break;
                    }
                } else if (selMenu2_Input[i] & INPUT_LEFT) {
                    switch (selMenu2_SetupRow) {
                        case 0:
                            break;
                        case 1:
                            debug_gPlayers[selMenu2_SetupPlayer].flags ^= 1;
                            break;
                        case 2:
                            if (debug_gPlayers[selMenu2_SetupPlayer].group == 0) {
                                debug_gPlayers[selMenu2_SetupPlayer].group = 3;
                            } else {
                                debug_gPlayers[selMenu2_SetupPlayer].group--;
                            }
                            break;
                        case 3:
                            if (debug_gPlayers[selMenu2_SetupPlayer].cpu_difficulty == 0) {
                                debug_gPlayers[selMenu2_SetupPlayer].cpu_difficulty = 3;
                            } else {
                                debug_gPlayers[selMenu2_SetupPlayer].cpu_difficulty--;
                            }
                            break;
                        case 4:
                            if (--debug_gPlayers[selMenu2_SetupPlayer].coins < 0) {
                                debug_gPlayers[selMenu2_SetupPlayer].coins = 999;
                            }
                            break;
                        case 5:
                            if (--debug_gPlayers[selMenu2_SetupPlayer].port == 0xFF) {
                                debug_gPlayers[selMenu2_SetupPlayer].port = 3;
                            }
                            break;
                    }
                } else if (selMenu2_Input[i] & (INPUT_OK | INPUT_CANCEL)) {
                    selMenu2_SetupEditF = 0;
                    selMenu2_SetupRow = 0;
                    return;
                } else if (selMenu2_Input[i] & INPUT_START) {
                    switch (selMenu2_SetupRow) {
                        case 2:
                            selMenu2_ShuffleGroups();
                            break;
                        case 5:
                            selMenu2_ShufflePads();
                            break;
                    }
                }
                break;
        }
    }
    if (selMenu2_SetupPlayer != 4) {
        x = (selMenu2_SetupPlayer % 2) * 144;
        x += 40;
        y = ((selMenu2_SetupPlayer / 2) * 7 + (line = selMenu2_SetupRow + 12) + 1) * 8;
    } else {
        x = 0x80;
        y = 0x58;
    }
    espPosSet(selMenu2_CursorSlot, x - 4, y);
}

/* the name of the chosen overlay rises and leaves a trail of sparks */
// NO-EFFECT-REVIEW: the empty "do { } while (0)" does nothing. Without it the compiler knows that echoY is 6 and folds it into the 8 below.
// The ROM adds them at run time. Tried: other ways to write y and the test behind it.
void selMenu2_UpdateTitleAnim(omObjData *obj) {
    s32 y;
    s32 i;
    s32 echoY;
    s32 echoFarY;
    u32 textX;

    echoFarY = 0xC;
    echoY = 6;
    rand8();
    sprintf(omDbgStrBuf, debug_ovl_table[selMenu2_Category * ROWS + selMenu2_Game].name);

    textX = (u32) (0x140 - (strlen(omDbgStrBuf) * 8)) >> 1;
    y = (selMenu2_Game + 0xA) * 9;
    do { } while (0); // no effect, see above
    if ((y - selMenu2_TitleRise) >= 0x31) {
        if (--selMenu2_SparkleWait == 0) {
            selMenu2_SparkleSlots[selMenu2_SparkleNum] = InitEspriteSlot(selMenu2_SparkleSprId, 0, 1);
            espAttrSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 0x4000);
            espPriSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 0x8000);
            espScaleSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 0.75f, 0.75f);
            espSpeedSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 8.0f);
            espPosSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], textX, ((y - selMenu2_TitleRise) + echoY + 8));
            espColorSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 0xFF, 0xFF, 0xBE);
            selMenu2_SparkleNum += 1;
            selMenu2_SparkleSlots[selMenu2_SparkleNum] = InitEspriteSlot(selMenu2_SparkleSprId, 0, 1);
            espAttrSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 0x4000);
            espPriSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 0x8000);
            espScaleSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 0.75f, 0.75f);
            espSpeedSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 8.0f);
            espPosSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], (textX + (strlen(debug_ovl_table[selMenu2_Category * ROWS + selMenu2_Game].name) * 8)), ((y - selMenu2_TitleRise) + echoY) + 8);
            espColorSet(selMenu2_SparkleSlots[selMenu2_SparkleNum], 255, 255, 0xBE);
            selMenu2_SparkleNum += 1;
            selMenu2_SparkleWait = 4;
        }

        selMenu2_TitleRise += 4;

        if (y < (y - selMenu2_TitleRise) + echoFarY) {
            echoFarY = (y - selMenu2_TitleRise) + echoFarY - y;
        }
        if (y < (y - selMenu2_TitleRise) + echoY) {
            echoY = (y - selMenu2_TitleRise) + echoY - y;
        }
        fontcolor = 9;
        DrawDebugText(textX, ((y - selMenu2_TitleRise) + echoFarY), omDbgStrBuf);
        fontcolor = 0xD;
        DrawDebugText(textX, ((y - selMenu2_TitleRise) + echoY), omDbgStrBuf);
    }

    for (i = 0; i < selMenu2_SparkleNum; i++) {
        if ((selMenu2_SparkleSlots[i] != -1) && (espAttrGet(selMenu2_SparkleSlots[i]) & 6)) {
            echoY = selMenu2_SparkleSlots[i];
            espKill(echoY);
            selMenu2_SparkleSlots[i] = -1;
        }
    }
    textX = strlen(omDbgStrBuf) * 8 - 0xA0;
    textX = 0xA0 - textX;
    textX >>= 1;
    fontcolor = 7;
    DrawDebugText((textX + 1), ((y + 1) - selMenu2_TitleRise), omDbgStrBuf);
    fontcolor = 0xF;
    DrawDebugText(textX, (y - selMenu2_TitleRise), omDbgStrBuf);
}

// Goes to the choice of characters.
void selMenu2_StartCharSelect(omObjData *obj) {
    obj->func = selMenu2_UpdateCharSelect;
}

/* the character select after an overlay is chosen */
void selMenu2_UpdateCharSelect(omObjData *obj) {
    ComCharPick pick;
    s16 color;
    s32 readyCount;
    u8 freeCount;
    u8 comNo;
    u8 comCount;
    s32 character;
    s32 i, j;

    readyCount = 0;
    if (selMenu2_StartF == 1) {
        if (WipeStatGet() == 0) {
            HuAudSeqFadeOut(0x28);
            selMenu2_ApplyPlayerSetup();
            GwSystem.chosenMinigameIndex = debug_ovl_table[selMenu2_Category * ROWS + selMenu2_Game].overlayID;
            GwSystem.current_player_index = 0;
            if (((selMenuMode == 0) || (selMenuMode == 2))) {
                if (selMenuMode == 0) {
                    _ClearFlag(FLAG_COASTER);
                } else {
                    _SetFlag(FLAG_COASTER);
                }
                omOvlCallEx(MgExplanationOvlGet(GwSystem.chosenMinigameIndex), 0, OM_OVLSTAT_MINIGAME | OM_OVLSTAT_FRAMEBUF_3);
                return;
            }
            if (selMenuMode == 1) {
                _ClearFlag(FLAG_COASTER);
                omOvlCallEx(debug_ovl_table[selMenu2_Category * ROWS + selMenu2_Game].ovl, 0,
                            OM_OVLSTAT_BOARD | OM_OVLSTAT_PAUSE | OM_OVLSTAT_FRAMEBUF_3);
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            readyCount += selMenu2_ReadyF[i] == 1;
        }
        comCount = 0;

        for (i = 0; i < 4; i++) {
            if (HuGetPadInserted(i) == 0) {
                pick.comPlayer[comCount++] = i;
            }
        }

        if (readyCount == gNumOfControllers) {
            if (readyCount < 4) {
                for (comNo = 0; comNo < comCount; comNo++) {
                    freeCount = 0;
                    for (i = 0; i < 6; i++) {
                        pick.freeChar[i] = 0;
                    }

                    for (i = 0; i < 6; i++) {
                        if (selMenu2_CharUsedF[i] == 0) {
                            pick.freeChar[freeCount++] = i;
                        }
                    }

                    if (freeCount == 1) {
                        gPlayers[pick.comPlayer[comNo]].character = pick.freeChar[0];
                        selMenu2_CharUsedF[pick.freeChar[0]] = 1;
                    } else {
                        u8 no = rand8() % freeCount;
                        gPlayers[pick.comPlayer[comNo]].character = pick.freeChar[no];
                        selMenu2_CharUsedF[pick.freeChar[no]] = 1;
                    }
                }
            }
            WipeColorSet(0, 0, 0);
            InitFadeOut(0, 0x14);
            selMenu2_StartF = 1;
            selMenuExplainF = 0;
            for (i = 0; i < 4; i++) {
                if ((HuGetPadInserted(i) != 0) && (HuPadBtn[i] & L_TRIG)) {
                    selMenuExplainF = 1;
                    break;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if ((HuGetPadInserted(i) != 0) && (HuPadBtnDown[i] & START_BUTTON)) {
                    for (j = 0; j < 4; j++) {
                        if (HuGetPadInserted(j) != 0) {
                            selMenu2_Input[j] |= INPUT_OK;
                        }
                    }
                }
            }

            for (i = 0; i < 4; i++) {
                if (HuGetPadInserted(i) == 0) {
                    sprintf(omDbgStrBuf, "------");
                    selMenu2_DrawShadowText(i * 56 + 56, 0x90, omDbgStrBuf, 0xF, 7);
                } else {
                    Hu3DModelAttrChange(selMenu2_CharModels[gPlayers[i].character], HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelPosSet(selMenu2_CharModels[gPlayers[i].character], (i * 0x1A4) - 650.0f, -120.0f, 0.0f);
                    Hu3DModelScaleSet(selMenu2_CharModels[gPlayers[i].character], 2.0f, 2.0f, 2.0f);
                    if (selMenu2_ReadyF[i] == 1) {
                        selMenu2_CharAngle[i] = 0.0f;
                    }
                    Hu3DModelRotSet(selMenu2_CharModels[gPlayers[i].character], 0.0f, selMenu2_CharAngle[i], 0.0f);
                    selMenu2_CharAngle[i] += 1.0f;
                    if (selMenu2_CharAngle[i] >= 360.0f) {
                        selMenu2_CharAngle[i] -= 360.0f;
                    }
                    color = (selMenu2_ReadyF[i] != 0) ? 0xF : 0xC;
                    sprintf(omDbgStrBuf, selMenu2_CharNames[gPlayers[i].character]);
                    selMenu2_DrawShadowText(i * 56 + 56, 0x90, omDbgStrBuf, color, color - 8);
                    if ((selMenu2_Input[i] & INPUT_OK) && (selMenu2_ReadyF[i] == 0)) {
                        selMenu2_ReadyF[i] = 1;
                        Hu3DMotionCopy(selMenu2_CharModels[gPlayers[i].character], selMenu2_ReadyMotions[gPlayers[i].character]);
                        Hu3DMotionAttrChange(selMenu2_CharModels[gPlayers[i].character], HU3D_MOTATTR_PAUSE, 0);
                        Hu3DMotionAttrChange(selMenu2_CharModels[gPlayers[i].character], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                        selMenu2_PlaySound(2);
                    } else if (selMenu2_Input[i] & INPUT_CANCEL) {
                        if (selMenu2_ReadyF[i] == 1) {
                            selMenu2_ReadyF[i] = 0;
                            Hu3DMotionCopy(selMenu2_CharModels[gPlayers[i].character], selMenu2_IdleMotions[gPlayers[i].character]);
                            Hu3DMotionAttrChange(selMenu2_CharModels[gPlayers[i].character], HU3D_MOTATTR_PAUSE, 0);
                            Hu3DMotionAttrChange(selMenu2_CharModels[gPlayers[i].character], HU3D_MOTATTR_LOOP, HU3D_MOTATTR_LOOP);
                            selMenu2_PlaySound(3);
                        }
                    }
                    if (selMenu2_ReadyF[i] == 0) {
                        if (selMenu2_Input[i] & INPUT_LEFT) {
                            character = gPlayers[i].character - 1;
                            selMenu2_PlaySound(0);

                            while (TRUE) {
                                if (character < 0) {
                                    character = 5;
                                }
                                if (selMenu2_CharUsedF[character] == 0) {
                                    break;
                                }
                                character--;
                            }
                        } else if (selMenu2_Input[i] & INPUT_RIGHT) {
                            character = gPlayers[i].character + 1;
                            selMenu2_PlaySound(0);

                            while (TRUE) {
                                if (character > 5) {
                                    character = 0;
                                }
                                if (selMenu2_CharUsedF[character] == 0) {
                                    break;
                                }
                                character++;
                            }
                        } else {
                            continue;
                        }

                        selMenu2_CharUsedF[gPlayers[i].character] = 0;
                        Hu3DModelAttrChange(selMenu2_CharModels[gPlayers[i].character], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                        gPlayers[i].character = character;
                        selMenu2_CharUsedF[gPlayers[i].character] = 1;
                        selMenu2_CharAngle[i] = 0.0f;
                    }
                }
            }
        }
    }
}

// Plays a sound of the menu.
void selMenu2_PlaySound(u16 no) {
    HuAudFXVolSet(HuAudFXPlay(selMenu2_SoundTbl[no].seNo), selMenu2_SoundTbl[no].vol);
}

// Goes to the next row that is in use.
void selMenu2_MoveGameCursor(s16 step) {
    s16 row;

    row = selMenu2_Game;
    do {
        row += step;
        if (row >= ROWS) {
            row = 0;
        } else if (row < 0) {
            row = ROWS - 1;
        }
    } while (debug_ovl_table[(selMenu2_Category * ROWS) + row].state == 1);
    selMenu2_Game = row;
}

// Goes to the next page that has rows.
void selMenu2_MoveCategory(s32 step) {
    u16 found;
    s32 j;
    s16 oldPage;
    s16 page;

    found = 0;
    oldPage = page = selMenu2_Category;
    do {
        page += step;
        if (page >= PAGES_MAX) {
            page = 0;
        } else if (page < 0) {
            page = PAGES_MAX - 1;
        }
        for (j = 0; j < ROWS; j++) {
            if (debug_ovl_table[page * ROWS + j].state == 0) {
                found = 1;
                break;
            }
        }
    } while (!found);

    selMenu2_Category = page;

    if (oldPage == -1) {
        selMenu2_Game = -1;
        selMenu2_MoveGameCursor(1);
        selMenu2_CategoryCursor[selMenu2_Category] = selMenu2_Game;
        return;
    }

    selMenu2_CategoryCursor[oldPage] = selMenu2_Game;
    selMenu2_Game = selMenu2_CategoryCursor[selMenu2_Category];
}

// Writes a text with a shadow.
void selMenu2_DrawShadowText(u16 x, u16 y, char *str, u16 color, u16 shadowColor) {
    fontcolor = shadowColor;
    DrawDebugText((x + 1), (y + 1), str);
    fontcolor = color;
    DrawDebugText(x, y, str);
}

// Takes the groups of the chosen overlay.
void selMenu2_SetDefaultGroups(void) {
    GW_PLAYER *player;
    u8 *groups;

    groups = debug_unkTable[debug_ovl_table[selMenu2_Category * ROWS + selMenu2_Game].overlayID - 1].groups;
    player = debug_gPlayers;
    (player++)->group = groups[0];
    (player++)->group = groups[1];
    (player++)->group = groups[2];
    (player++)->group = groups[3];
}

// Copies the choices to the players.
void selMenu2_ApplyPlayerSetup(void) {
    s32 i;
    GW_PLAYER *player;
    GW_PLAYER *debugPlayer;

    for (i = 0; i < MAX_PLAYERS; i++) {
        debugPlayer = &debug_gPlayers[i];
        player = &gPlayers[i];

        player->flags = debugPlayer->flags;
        player->group = debugPlayer->group;
        player->port = debugPlayer->port;
        player->cpu_difficulty = debugPlayer->cpu_difficulty;
        player->coins = debugPlayer->coins;
    }
}

// Gives every player another group.
void selMenu2_ShuffleGroups(void) {
    u8 groups[MAX_PLAYERS];
    u8 used[MAX_PLAYERS];
    s32 i;
    s32 randInt;

    for (i = 0; i < MAX_PLAYERS; i++) {
        groups[i] = debug_gPlayers[i].group;
        used[i] = 0;
    }

    for (i = 0; i < MAX_PLAYERS; i++) {
        while (TRUE) {
            randInt = rand8() & 3;
            if (used[randInt] != 1) {
                break;
            }
        }
        used[randInt] = 1;
        debug_gPlayers[i].group = groups[randInt];
    }
}

// Gives the controllers out at random.
void selMenu2_ShufflePads(void) {
    u8 used[MAX_PLAYERS];
    s32 i;
    s32 randInt;

    for (i = 0; i < MAX_PLAYERS; i++) {
        used[i] = 0;
    }

    for (i = 0; i < MAX_PLAYERS; i++) {
        while (TRUE) {
            randInt = rand8() & 3;
            if (used[randInt] != 1) {
                break;
            }
        }
        used[randInt] = 1;
        debug_gPlayers[i].port = randInt;
    }
}
