#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"

typedef struct UnkActor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk04[0x2A];
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ char unk30[0x18];
} UnkActor;

extern omObjData *D_80108100_212050_TotemPolePound;
extern omObjData *D_80107410_211360_TotemPolePound;
extern UnkActor D_801072F0_211240_TotemPolePound[];
extern u16 D_800FA606_FB206;
extern const s16 D_80107244_211194_TotemPolePound[];

void func_801069A0_2108F0_TotemPolePound(void);
void func_801066EC_21063C_TotemPolePound(void);
void func_80106710_210660_TotemPolePound(omObjData *obj);
void func_80102CB4_20CC04_TotemPolePound(omObjData *);
void func_8010289C_20C7EC_TotemPolePound(omObjData *, s32);
void func_80105558_20F4A8_TotemPolePound(omObjData *);
void func_8000C018_CC18(u16);
void func_801034A4_20D3F4_TotemPolePound(omObjData *);
s32 func_80018F58_19B58(s32);
void func_801068B0_210800_TotemPolePound(omObjData *);

void func_80102800_20C750_TotemPolePound(void) {
    func_801069A0_2108F0_TotemPolePound();
}

void func_8010281C_20C76C_TotemPolePound(s32 arg0) {
    D_800F9D24_FA924[gPlayers[arg0].port] = 0;
    D_8010163C_10223C[gPlayers[arg0].port] = 0;
    D_800F870C_F930C[gPlayers[arg0].port] = 0;
    D_800FDC94_FE894[gPlayers[arg0].port] = 0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_8010289C_20C7EC_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_801028D8_20C828_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_8010295C_20C8AC_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_801029BC_20C90C_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80102AC0_20CA10_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80102B0C_20CA5C_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80102B78_20CAC8_TotemPolePound);

void func_80102BDC_20CB2C_TotemPolePound(void) {
}

void func_80102BE4_20CB34_TotemPolePound(void) {
}

void func_80102BEC_20CB3C_TotemPolePound(void) {
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80102BF4_20CB44_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80102CB4_20CC04_TotemPolePound);

void func_80102E10_20CD60_TotemPolePound(void) {
    D_80108100_212050_TotemPolePound = omAddObj(300, 0, 0, -1, func_80102CB4_20CC04_TotemPolePound);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80102E4C_20CD9C_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80102FBC_20CF0C_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80103078_20CFC8_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_8010326C_20D1BC_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80103424_20D374_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_801034A4_20D3F4_TotemPolePound);

void func_8010363C_20D58C_TotemPolePound(void) {
    u32 i;

    for (i = 0; i < 4; i++) {
        UnkActor *actor = &D_801072F0_211240_TotemPolePound[(u16)(i + 5)];
        omObjData *obj = omAddObj(100, 1, 0, -1, func_801034A4_20D3F4_TotemPolePound);

        obj->work[0] = i + 5;
        obj->work[1] = i;
        actor->unk2E = i + 5;
        actor->obj = obj;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_801036DC_20D62C_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80103734_20D684_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80103870_20D7C0_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_801038E4_20D834_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80103950_20D8A0_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_801039B0_20D900_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80103A4C_20D99C_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80103ABC_20DA0C_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80103AEC_20DA3C_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80103B2C_20DA7C_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80103BB4_20DB04_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80103C48_20DB98_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80103D64_20DCB4_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80103E24_20DD74_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80103FAC_20DEFC_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80103FE4_20DF34_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80104018_20DF68_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_8010404C_20DF9C_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80104094_20DFE4_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80104124_20E074_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80104218_20E168_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80104334_20E284_TotemPolePound);

s32 func_80104518_20E468_TotemPolePound(omObjData *obj) {
    func_8010289C_20C7EC_TotemPolePound(obj, 7);
    func_80029E80_2AA80(obj->model[0], 2, 2);
    return 2;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80104558_20E4A8_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_8010457C_20E4CC_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_801045DC_20E52C_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80104630_20E580_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_801046D0_20E620_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_801047D4_20E724_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_801048A8_20E7F8_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80104AB0_20EA00_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80104B98_20EAE8_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80104C9C_20EBEC_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80104D18_20EC68_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80105210_20F160_TotemPolePound);

void func_801052C8_20F218_TotemPolePound(void) {
    u32 i;

    for (i = 0; i < 2; i++) {
        D_800F94A8_FA0A8[i] = 2100.0f;
        D_80102770_103370[i].x = 350.0f;
        D_80102770_103370[i].y = 0.0f;
        D_80102770_103370[i].z = 0.0f;
        D_801013B0_101FB0[i].x = 0.0f;
        D_801013B0_101FB0[i].y = 280.0f;
        D_801013B0_101FB0[i].z = 0.0f;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80105368_20F2B8_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80105558_20F4A8_TotemPolePound);

void func_80105794_20F6E4_TotemPolePound(void) {
    func_8000C018_CC18(D_800F8FE0_F9BE0);
    D_80107410_211360_TotemPolePound = omAddObj(10, 4, 0, -1, func_80105558_20F4A8_TotemPolePound);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_801057DC_20F72C_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_801058DC_20F82C_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80105A64_20F9B4_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80105C64_20FBB4_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80105E98_20FDE8_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80105EEC_20FE3C_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80105F20_20FE70_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80105F54_20FEA4_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80105F90_20FEE0_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80105FC8_20FF18_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80106064_20FFB4_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_8010610C_21005C_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_801061FC_21014C_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80106294_2101E4_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_80106384_2102D4_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_801063D0_210320_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_801064CC_21041C_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_8010661C_21056C_TotemPolePound);

void func_801066EC_21063C_TotemPolePound(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

void func_80106710_210660_TotemPolePound(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        obj->func = func_801066EC_21063C_TotemPolePound;
    }
}

void func_80106748_210698_TotemPolePound(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        InitFadeOut(0, 20);
        obj->func = func_80106710_210660_TotemPolePound;
        func_800794A8_7A0A8(40);
        func_80079614_7A214(40);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_801067A0_2106F0_TotemPolePound);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", func_801068B0_210800_TotemPolePound);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_29_TotemPolePound/20C750", D_80107244_211194_TotemPolePound);

void func_801069A0_2108F0_TotemPolePound(void) {
    omObjData *obj;

    func_8002D4D0_2E0D0(50);
    func_80020D20_21920(50);
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_80026DAC_279AC(1, 64, 64, 96);
    func_80026E00_27A00(1, -20.0f, 64.0f, 99.0f);
    obj = omAddObj(0x7FDA, 0, 0, -1, func_80079FF4_7ABF4);
    obj->work[0] = 2;
    omSetStatBit(obj, 0xA0);
    func_80018E30_19A30(2);
    func_80018F58_19B58(2);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(0, 22.386f, 80.0f, 8000.0f);
    ScissorSet(1, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(1, 22.386f, 80.0f, 8000.0f);
    D_800FA606_FB206 = 0;
    D_800FC87A_FD47A = 0;
    D_800F8FE0_F9BE0 = 0;
    omAddObj(1000, 0, 0, -1, func_801068B0_210800_TotemPolePound);
    omAddObj(1000, 0, 0, -1, func_80106748_210698_TotemPolePound);
    func_8007273C_7333C(D_80107244_211194_TotemPolePound, 0);
    func_8007273C_7333C(D_80107244_211194_TotemPolePound, 1);
}
