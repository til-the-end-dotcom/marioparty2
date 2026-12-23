#include "common.h"
#include "game/mgplayer.h"
#include "engine/graphics.h"

typedef struct UnkActor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk04[0x44];
} UnkActor;

extern omObjData *D_80108758_1F7498_MechaMarathon;
extern omObjData *D_801087A0_1F74E0_MechaMarathon;
extern omObjData *D_80108710_1F7450_MechaMarathon;
extern s16 D_80108498_1F71D8_MechaMarathon[];
extern s16 D_80108476_1F71B6_MechaMarathon;
extern void *D_80108578_1F72B8_MechaMarathon[2];
extern s16 D_80108580_1F72C0_MechaMarathon;
extern char *D_801081A0_1F6EE0_MechaMarathon[];
extern UnkActor D_80108878_1F75B8_MechaMarathon[];
extern u16 D_800FA606_FB206;
extern const s16 D_80108450_1F7190_MechaMarathon[];

void func_80107D0C_1F6A4C_MechaMarathon(void);
void func_801032B8_1F1FF8_MechaMarathon(omObjData *);
void func_8010384C_1F258C_MechaMarathon(omObjData *);
void func_801076A4_1F63E4_MechaMarathon(omObjData *);
void func_801052C0_1F4000_MechaMarathon(omObjData *);
void func_80107808_1F6548_MechaMarathon(omObjData *);
void func_801068A8_1F55E8_MechaMarathon(omObjData *);
s32 func_80018F58_19B58(s32);
void func_80107C1C_1F695C_MechaMarathon(omObjData *);

void func_80102800_1F1540_MechaMarathon(void) {
    func_80107D0C_1F6A4C_MechaMarathon();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_8010281C_1F155C_MechaMarathon);

void func_8010296C_1F16AC_MechaMarathon(s16 seId, s16 player) {
    if (D_80108498_1F71D8_MechaMarathon[player] != -1) {
        func_80079848_7A448(D_80108498_1F71D8_MechaMarathon[player]);
    }
    D_80108498_1F71D8_MechaMarathon[player] = func_80079798_7A398(seId, player);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_801029E8_1F1728_MechaMarathon);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", D_80108270_1F6FB0_MechaMarathon);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_80102D60_1F1AA0_MechaMarathon);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_801032B8_1F1FF8_MechaMarathon);

void func_801036D8_1F2418_MechaMarathon(void) {
    D_80108758_1F7498_MechaMarathon = omAddObj(10, 12, 0, -1, func_801032B8_1F1FF8_MechaMarathon);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_80103714_1F2454_MechaMarathon);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", D_80108288_1F6FC8_MechaMarathon);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_8010384C_1F258C_MechaMarathon);

void func_80103BEC_1F292C_MechaMarathon(void) {
    D_801087A0_1F74E0_MechaMarathon = omAddObj(20, 6, 0, -1, func_8010384C_1F258C_MechaMarathon);
}

void func_80103C28_1F2968_MechaMarathon(s32 arg0) {
    D_800F9D24_FA924[gPlayers[arg0].port] = 0;
    D_8010163C_10223C[gPlayers[arg0].port] = 0;
    D_800F870C_F930C[gPlayers[arg0].port] = 0;
    D_800FDC94_FE894[gPlayers[arg0].port] = 0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_80103CA8_1F29E8_MechaMarathon);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", D_801082A0_1F6FE0_MechaMarathon);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", D_801082A8_1F6FE8_MechaMarathon);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", D_801082B0_1F6FF0_MechaMarathon);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_80103D34_1F2A74_MechaMarathon);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_80104104_1F2E44_MechaMarathon);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_8010489C_1F35DC_MechaMarathon);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_80104BE0_1F3920_MechaMarathon);

void func_80104D08_1F3A48_MechaMarathon(omObjData *obj, u8 anim) {
    s8 character = gPlayers[obj->work[0]].character;

    func_8003E888_3F488(D_80108580_1F72C0_MechaMarathon);
    D_80108580_1F72C0_MechaMarathon = func_8003D8F0_3E4F0(D_800FC834_FD434[obj->model[0]].hmf, D_80108578_1F72B8_MechaMarathon[anim], 0, D_801081A0_1F6EE0_MechaMarathon[character]);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", D_801082E8_1F7028_MechaMarathon);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", D_801082F4_1F7034_MechaMarathon);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", D_80108300_1F7040_MechaMarathon);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", D_8010830C_1F704C_MechaMarathon);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", D_80108318_1F7058_MechaMarathon);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", D_80108324_1F7064_MechaMarathon);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_80104DC8_1F3B08_MechaMarathon);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_801052C0_1F4000_MechaMarathon);

void func_80105708_1F4448_MechaMarathon(s32 arg0) {
    omObjData *obj = omAddObj(100, 2, 4, -1, func_801052C0_1F4000_MechaMarathon);

    obj->work[0] = arg0;
    D_80108710_1F7450_MechaMarathon = obj;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_80105754_1F4494_MechaMarathon);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", D_80108354_1F7094_MechaMarathon);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", D_8010836C_1F70AC_MechaMarathon);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", D_80108384_1F70C4_MechaMarathon);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", D_8010839C_1F70DC_MechaMarathon);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_801057B0_1F44F0_MechaMarathon);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_801068A8_1F55E8_MechaMarathon);

void func_80106CF4_1F5A34_MechaMarathon(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        UnkActor *actor = &D_80108878_1F75B8_MechaMarathon[i];
        omObjData *obj = omAddObj(300, 3, 4, -1, func_801068A8_1F55E8_MechaMarathon);

        obj->work[0] = i + 9;
        obj->work[1] = gPlayers[i].character;
        actor->obj = obj;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_80106DC0_1F5B00_MechaMarathon);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", D_80108424_1F7164_MechaMarathon);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_801070DC_1F5E1C_MechaMarathon);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_80107524_1F6264_MechaMarathon);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_80107644_1F6384_MechaMarathon);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_801076A4_1F63E4_MechaMarathon);

void func_80107730_1F6470_MechaMarathon(omObjData *obj) {
    func_800691FC_69DFC(10, 10, 160, 28);
    obj->func = func_801076A4_1F63E4_MechaMarathon;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_80107770_1F64B0_MechaMarathon);

void func_801077E4_1F6524_MechaMarathon(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

void func_80107808_1F6548_MechaMarathon(omObjData *obj) {
    s16 i;

    if (func_8008F618_90218() == 0) {
        if (D_80108476_1F71B6_MechaMarathon != -1) {
            for (i = 0; i < 2; i++) {
                DataClose(D_80108578_1F72B8_MechaMarathon[i]);
            }
        }
        obj->func = func_801077E4_1F6524_MechaMarathon;
    }
}

void func_8010789C_1F65DC_MechaMarathon(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        InitFadeOut(0, 20);
        func_800794A8_7A0A8(40);
        func_80079614_7A214(40);
        obj->func = func_80107808_1F6548_MechaMarathon;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_801078F4_1F6634_MechaMarathon);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", func_80107C1C_1F695C_MechaMarathon);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_25_MechaMarathon/1F1540", D_80108450_1F7190_MechaMarathon);

void func_80107D0C_1F6A4C_MechaMarathon(void) {
    omObjData *obj;

    func_8002D4D0_2E0D0(30);
    func_80020D20_21920(20);
    omInitObjMan(30, 0);
    func_80079128_79D28();
    func_80026D28_27928(1);
    func_80026E00_27A00(0, -100.0f, 60.0f, 100.0f);
    func_80026DAC_279AC(0, 144, 144, 144);
    func_80026E00_27A00(1, -100.0f, 60.0f, 100.0f);
    func_80026DAC_279AC(1, 255, 255, 255);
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
    omAddObj(900, 0, 0, -1, func_80107C1C_1F695C_MechaMarathon);
    omAddObj(900, 0, 0, -1, func_8010789C_1F65DC_MechaMarathon);
    func_8007273C_7333C(D_80108450_1F7190_MechaMarathon, 0);
    func_8007273C_7333C(D_80108450_1F7190_MechaMarathon, 1);
}
