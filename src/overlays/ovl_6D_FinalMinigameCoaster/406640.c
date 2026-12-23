#include "common.h"

typedef struct Unk_800FD8A8 {
    u8 unk0;
    u8 unk1;
    char unk2[2];
    s8 unk4;
} Unk_800FD8A8;

extern Unk_800FD8A8 D_800FD8A8_FE4A8;
extern s32 D_800CD2C4_CDEC4;
extern s32 D_801062A0_40A0E0_FinalMinigameCoaster;
extern s32 D_801062A4_40A0E4_FinalMinigameCoaster;
extern s32 D_801062A8_40A0E8_FinalMinigameCoaster;
extern u8 D_01164160[];
extern s32 D_801064AC_40A2EC_FinalMinigameCoaster[];
extern s8 D_800FD8AC;

void func_8005E584_5F184(void);
void func_80067E6C_68A6C(s32);
void func_800740AC_74CAC(void);
void func_8007E018_7EC18(void);
void func_8007E070_7EC70(void);
s32 func_80075390_75F90(s32);
void func_80105CE8_409B28_FinalMinigameCoaster(void);
void func_80105FBC_409DFC_FinalMinigameCoaster(omObjData *);
void func_80106018_409E58_FinalMinigameCoaster(void);
void func_80106160_409FA0_FinalMinigameCoaster(void);
void func_80106214_40A054_FinalMinigameCoaster(void);
void func_80106054_409E94_FinalMinigameCoaster(void);
void func_80050AE0_516E0(void);
void func_80050E1C_51A1C(void);
s16 func_8005AAC0_5B6C0(s32, s32, s16, s16);
void func_80057534_58134(s32);
void func_80057730_58330(s32, s32);
void func_8005762C_5822C(s32);

void func_80102800_406640_FinalMinigameCoaster(void) {
    GwSystem.current_board_index = 7;
    omInitObjMan(50, 20);
    func_80106160_409FA0_FinalMinigameCoaster();
    func_80106018_409E58_FinalMinigameCoaster();
    func_80088640_89240();
    func_8005E570_5F170();
    omAddPrcObj(&func_80105CE8_409B28_FinalMinigameCoaster, 0x300U, 0x2000, 0);
    omAddObj(0x1000, 0, 0, -1, &func_80105FBC_409DFC_FinalMinigameCoaster);
    gPlayers[0].character = D_800FD8A8_FE4A8.unk0;
    gPlayers[1].character = D_800FD8A8_FE4A8.unk1;
    if (D_800FD8A8_FE4A8.unk4 == 2) {
        if (D_800CD414_CE014 == 0) {
            if (func_80075390_75F90(8) != 0) {
                PlayMusic(0x3D);
            } else {
                PlayMusic(0x13);
            }
        }
    } else {
        PlayMusic(15);
    }
}

void func_801028E0_406720_FinalMinigameCoaster(s16 arg0) {
    s32 thing = 1 << gPlayers[0].port;
    func_8008D59C_8E19C(arg0, thing);
}

void func_80102914_406754_FinalMinigameCoaster(s32 message, s32 x, s32 y) {
    s16 size[2];
    s16 window;

    func_8008DACC_8E6CC(1, size, message);
    window = func_8005AAC0_5B6C0((320 - size[0]) / 2 + x, y, size[0], size[1]);
    func_800890CC_89CCC(window, message, -1, -1);
    func_80089A48_8A648(window, 0);
    func_80057534_58134(window);
    func_80057730_58330(window, 0);
    func_8005762C_5822C(window);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6D_FinalMinigameCoaster/406640", func_801029C8_406808_FinalMinigameCoaster);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6D_FinalMinigameCoaster/406640", func_80102AEC_40692C_FinalMinigameCoaster);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_6D_FinalMinigameCoaster/406640", D_801064C0_40A300_FinalMinigameCoaster);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_6D_FinalMinigameCoaster/406640", D_801064C8_40A308_FinalMinigameCoaster);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6D_FinalMinigameCoaster/406640", func_80102C00_406A40_FinalMinigameCoaster);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6D_FinalMinigameCoaster/406640", func_801031D0_407010_FinalMinigameCoaster);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_6D_FinalMinigameCoaster/406640", D_801064D0_40A310_FinalMinigameCoaster);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6D_FinalMinigameCoaster/406640", func_8010370C_40754C_FinalMinigameCoaster);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6D_FinalMinigameCoaster/406640", func_80103E04_407C44_FinalMinigameCoaster);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6D_FinalMinigameCoaster/406640", func_80104270_4080B0_FinalMinigameCoaster);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6D_FinalMinigameCoaster/406640", func_801042DC_40811C_FinalMinigameCoaster);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6D_FinalMinigameCoaster/406640", func_80104380_4081C0_FinalMinigameCoaster);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6D_FinalMinigameCoaster/406640", func_80104AFC_40893C_FinalMinigameCoaster);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6D_FinalMinigameCoaster/406640", func_8010565C_40949C_FinalMinigameCoaster);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6D_FinalMinigameCoaster/406640", func_80105CE8_409B28_FinalMinigameCoaster);

void func_80105EC0_409D00_FinalMinigameCoaster(void) {
    s16 minigameOverlayID;

    if (func_8008F618_90218() == 0) {
        if (D_801062A0_40A0E0_FinalMinigameCoaster != 0) {
            func_80075424_76024(0);
            _ClearFlag(0);
            func_8007E018_7EC18();
            func_8007E070_7EC70();
            func_800740AC_74CAC();
        }
        func_80106214_40A054_FinalMinigameCoaster();
        func_80106054_409E94_FinalMinigameCoaster();
        func_8008CE5C_8DA5C();
        func_8005E584_5F184();
        if (D_801062A4_40A0E4_FinalMinigameCoaster != 0) {
            _SetFlag(0xE);
            D_800CD2C4_CDEC4++;
            func_80067E6C_68A6C(0x27);
            minigameOverlayID = func_8003F6F0_402F0(GwSystem.chosenMinigameIndex);
            omOvlCallEx(minigameOverlayID, 0, 0x94);
            omOvlHisChg(1, 0x6D, 1, 0x192);
            return;
        }
        _ClearFlag(0xE);
        omOvlReturnEx(1);
    }
}

void func_80105FBC_409DFC_FinalMinigameCoaster(omObjData *obj) {
    if (D_801011FC_101DFC != 0) {
        InitFadeOut(2, 16);
        if (D_801062A8_40A0E8_FinalMinigameCoaster != 0) {
            func_800794A8_7A0A8(60);
        }
        obj->func = func_80105EC0_409D00_FinalMinigameCoaster;
    }
}

void func_80106018_409E58_FinalMinigameCoaster(void) {
    func_800433D8_43FD8();
    func_8005E2B8_5EEB8();
    func_800593C0_59FC0();
    func_8005965C_5A25C();
    func_800581A0_58DA0();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_6D_FinalMinigameCoaster/406640", func_80106054_409E94_FinalMinigameCoaster);

void func_80106160_409FA0_FinalMinigameCoaster(void) {
    func_80018E30_19A30(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_80050A30_51630(D_01164160);
    func_80050E00_51A00(D_801064AC_40A2EC_FinalMinigameCoaster[D_800FD8AC]);
}

void func_80106214_40A054_FinalMinigameCoaster(void) {
    func_80050E1C_51A1C();
    func_80050AE0_516E0();
}
