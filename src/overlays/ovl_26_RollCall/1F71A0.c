#include "common.h"
#include "engine/graphics.h"
#include "game/mgplayer.h"
#include "game/mgobj.h"
#include "types.h"
#include "game/mgactor.h"

#define ST_IS_ZERO(x) (((x) <= 0.002f) & ((x) >= -0.002f))
#define ST_WRAP360(x) ((x) >= 360.0f ? (x) - 360.0f : ((x) < 0.0f ? (x) + 360.0f : (x)))

typedef struct RollCallObj {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk04[0x44];
} RollCallObj; // sizeof 0x48

void func_80109660_1FE000_RollCall(void);
void func_80108D10_1FD6B0_RollCall(void);
void func_80108D34_1FD6D4_RollCall(omObjData *obj);
f32 func_80109844_1FE1E4_RollCall(f32 x);
void func_80109994_1FE334_RollCall(Vec *from, Vec *to, Vec *out);
void func_80102994_1F7334_RollCall(omObjData *);
void func_80102C58_1F75F8_RollCall(omObjData *);
void func_801031C0_1F7B60_RollCall(omObjData *obj);
void func_8010327C_1F7C1C_RollCall(omObjData *obj);

extern u16 D_8010163C_10223C[4];
extern s16 D_8010A4C8_1FEE68_RollCall;
void func_8010439C_1F8D3C_RollCall(omObjData *obj);
void func_8010583C_1FA1DC_RollCall(omObjData *obj);
void func_80105DF4_1FA794_RollCall(omObjData *obj);
void func_8010759C_1FBF3C_RollCall(omObjData *obj);
void func_8010791C_1FC2BC_RollCall(omObjData *obj, s32 arg1);
void func_80109538_1FDED8_RollCall(omObjData *obj);
void func_80108D6C_1FD70C_RollCall(omObjData *obj);
extern RollCallObj D_8010A5B0_1FEF50_RollCall[];
extern const s16 D_8010A490_1FEE30_RollCall[];
extern s16 D_8010A540_1FEEE0_RollCall[];

void func_80102800_1F71A0_RollCall(void) {
    func_80109660_1FE000_RollCall();
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_8010281C_1F71BC_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80102968_1F7308_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80102994_1F7334_RollCall);

void func_80102A9C_1F743C_RollCall(void) {
    D_8010A5B0_1FEF50_RollCall[4].obj = omAddObj(10, 1, 0, -1, func_80102994_1F7334_RollCall);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80102AD8_1F7478_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80102C58_1F75F8_RollCall);

void func_80102DD8_1F7778_RollCall(void) {
    D_8010A5B0_1FEF50_RollCall[6].obj = omAddObj(500, 0, 0, -1, func_80102C58_1F75F8_RollCall);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80102E14_1F77B4_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80102E54_1F77F4_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80103168_1F7B08_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_801031C0_1F7B60_RollCall);

void func_80103238_1F7BD8_RollCall(omObjData *obj) {
    if (func_80069538_6A138() == 0) {
        D_8010A4C8_1FEE68_RollCall = 60;
        func_8006D518_6E118();
        obj->func = func_801031C0_1F7B60_RollCall;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_8010327C_1F7C1C_RollCall);

void func_8010331C_1F7CBC_RollCall(omObjData *obj) {
    func_800691FC_69DFC(0xA, 30, 160, 28);
    D_8010A4C8_1FEE68_RollCall = 901;
    obj->func = func_8010327C_1F7C1C_RollCall;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80103368_1F7D08_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_801033B8_1F7D58_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80103434_1F7DD4_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80103894_1F8234_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_801039E4_1F8384_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80103B24_1F84C4_RollCall);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", D_8010A400_1FEDA0_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80103E98_1F8838_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_801041E0_1F8B80_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_801042EC_1F8C8C_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_8010439C_1F8D3C_RollCall);

void func_801045E8_1F8F88_RollCall(void) {
    omObjData *obj;
    RollCallObj *slot;
    s16 i;

    for (i = 40; i < 43; i++) {
        slot = &D_8010A5B0_1FEF50_RollCall[i];
        obj = omAddObj(300, 1, 0, -1, func_8010439C_1F8D3C_RollCall);
        omSetStatBit(obj, 0xA0);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80104698_1F9038_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80104BFC_1F959C_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80104D34_1F96D4_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80104E38_1F97D8_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_8010516C_1F9B0C_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_8010562C_1F9FCC_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80105738_1FA0D8_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_8010583C_1FA1DC_RollCall);

void func_80105D44_1FA6E4_RollCall(void) {
    omObjData *obj;
    RollCallObj *slot;
    s16 i;

    for (i = 40; i < 45; i++) {
        slot = &D_8010A5B0_1FEF50_RollCall[i];
        obj = omAddObj(300, 2, 0, -1, func_8010583C_1FA1DC_RollCall);
        omSetStatBit(obj, 0xA0);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80105DF4_1FA794_RollCall);

void func_80106078_1FAA18_RollCall(omObjData *obj) {
    obj->model[0] = func_80018A30_19630(0x3B000E, 0x14B9);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 4.0f;
    func_80029714_2A314(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    func_800297E8_2A3E8(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    func_800298A4_2A4A4(obj->model[0], 4, 4);
    func_80029E80_2AA80(obj->model[0], 1, 1);
    obj->func = func_80105DF4_1FA794_RollCall;
}

void func_80106138_1FAAD8_RollCall(void) {
    omObjData *obj;
    RollCallObj *slot;
    s16 i;

    for (i = 45; i < 50; i++) {
        slot = &D_8010A5B0_1FEF50_RollCall[i];
        obj = omAddObj(450, 2, 0, -1, func_80106078_1FAA18_RollCall);
        omSetStatBit(obj, 0xA0);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_801061E8_1FAB88_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_801067D0_1FB170_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80106900_1FB2A0_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80106ADC_1FB47C_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80106B14_1FB4B4_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80106BD8_1FB578_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_801070B8_1FBA58_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80107400_1FBDA0_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_801074EC_1FBE8C_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_8010759C_1FBF3C_RollCall);

void func_801077EC_1FC18C_RollCall(void) {
    omObjData *obj;
    RollCallObj *slot;
    s16 i;

    for (i = 40; i < 43; i++) {
        slot = &D_8010A5B0_1FEF50_RollCall[i];
        obj = omAddObj(300, 2, 0, -1, func_8010759C_1FBF3C_RollCall);
        omSetStatBit(obj, 0xA0);
        obj->work[0] = i;
        slot->obj = obj;
    }
}

void func_8010789C_1FC23C_RollCall(s32 arg0) {
    D_800F9D24_FA924[gPlayers[arg0].port] = 0;
    D_8010163C_10223C[gPlayers[arg0].port] = 0;
    D_800F870C_F930C[gPlayers[arg0].port] = 0;
    D_800FDC94_FE894[gPlayers[arg0].port] = 0;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_8010791C_1FC2BC_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80107958_1FC2F8_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_801079DC_1FC37C_RollCall);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", D_8010A450_1FEDF0_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80107A3C_1FC3DC_RollCall);

void func_80107B94_1FC534_RollCall(omObjData *obj) {
    func_8010791C_1FC2BC_RollCall(obj, 3);
    func_80029E80_2AA80(obj->model[0], 1, 0);
}

void func_80107BD0_1FC570_RollCall(omObjData *obj) {
    func_8010791C_1FC2BC_RollCall(obj, 1);
    func_80029E80_2AA80(obj->model[0], 2, 2);
}

void func_80107C0C_1FC5AC_RollCall(omObjData *obj) {
    func_8010791C_1FC2BC_RollCall(obj, 0);
    func_80029E80_2AA80(obj->model[0], 2, 2);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80107C48_1FC5E8_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80107DE4_1FC784_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80107EFC_1FC89C_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_801081B8_1FCB58_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80108478_1FCE18_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80108C04_1FD5A4_RollCall);

void func_80108D10_1FD6B0_RollCall(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

void func_80108D34_1FD6D4_RollCall(omObjData *obj) {
    if (func_8008F618_90218() == 0) {
        obj->func = func_80108D10_1FD6B0_RollCall;
    }
}

void func_80108D6C_1FD70C_RollCall(omObjData *obj) {
    if (D_801011FC_101DFC == 1) {
        InitFadeOut(0, 20);
        obj->func = func_80108D34_1FD6D4_RollCall;
        func_800794A8_7A0A8(40);
        func_80079614_7A214(40);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80108DC4_1FD764_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80108DEC_1FD78C_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80108FEC_1FD98C_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80109198_1FDB38_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80109338_1FDCD8_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_8010945C_1FDDFC_RollCall);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_26_RollCall/1F71A0", func_80109538_1FDED8_RollCall);

const s16 D_8010A490_1FEE30_RollCall[] = {0x8260, 0x8261, 0x8262, 0};

void func_80109660_1FE000_RollCall(void) {
    s16 camIndex;

    func_8002D4D0_2E0D0(50);
    func_80020D20_21920(0x134);
    omInitObjMan(80, 0);
    func_80079128_79D28();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, func_80079E60_7AA60), 0xA0);
    func_80018E30_19A30(1);
    camIndex = func_80018E78_19A78();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(camIndex, 35.0f, 80.0f, 8000.0f);
    func_80026D28_27928(1);
    func_80026E00_27A00(0, -20.0f, 40.0f, 100.0f);
    func_80026DAC_279AC(0, 0x90, 0x90, 0x90);
    func_80026E00_27A00(1, -20.0f, 40.0f, 100.0f);
    func_80026DAC_279AC(1, 0xFF, 0xFF, 0xFF);
    D_800FA606_FB206 = 0;
    D_800FC87A_FD47A = 0;
    D_800F8FE0_F9BE0 = 0;
    omAddObj(1000, 0, 0, -1, func_80109538_1FDED8_RollCall);
    omAddObj(2000, 0, 0, -1, func_80108D6C_1FD70C_RollCall);
    func_8007273C_7333C(D_8010A490_1FEE30_RollCall, 0);
    func_8007273C_7333C(D_8010A490_1FEE30_RollCall, 1);
}

f32 func_80109844_1FE1E4_RollCall(f32 x) {
    s32 region;
    s32 n;
    f32 t;

    if (x > 1.0f) {
        region = 1;
        x = 1.0f / x;
    } else if (x < -1.0f) {
        region = -1;
        x = 1.0f / x;
    } else {
        region = 0;
    }
    t = 0.0f;
    for (n = 6; n > 0; n--) {
        t = n * n * x * x / (n * 2 + 1 + t);
    }
    if (t != -1.0f) {
        if (region > 0) {
            return 1.5707963267948966 - x / (t + 1.0f);
        }
        if (region < 0) {
            return -1.5707963267948966 - x / (t + 1.0f);
        }
        return x / (t + 1.0f);
    }
    return 0.0f;
}

void func_80109994_1FE334_RollCall(Vec *from, Vec *to, Vec *out) {
    Vec d;
    Vec a;
    Vec b;
    f32 len;
    f32 yaw;
    f32 pitch;

    a.x = from->x;
    a.y = from->y;
    a.z = from->z;
    b.x = to->x;
    b.y = to->y;
    b.z = to->z;
    d.x = b.x - a.x;
    d.y = b.y - a.y;
    d.z = b.z - a.z;
    len = func_800B1830_B2430(d.x * d.x + d.z * d.z);
    if (ST_IS_ZERO(len)) {
        len = 0.0f;
        yaw = 0.0f;
        if (!(d.y > 0.0001f) && d.y < 0.0001f) {
            pitch = 0.0f;
        } else {
            pitch = 180.0f;
        }
    } else {
        if (d.x != 0.0f && d.z != 0.0f) {
            yaw = func_80109844_1FE1E4_RollCall(d.x / d.z) * 57.29577951308232;
        } else if (d.z == 0.0f) {
            yaw = (d.x >= 0.0f) ? 90.0f : 270.0f;
        } else {
            yaw = 0.0f;
        }
        if (d.z < 0.0f) {
            yaw -= 180.0f;
        }
        if (len != 0.0f && d.y != 0.0f) {
            pitch = func_80109844_1FE1E4_RollCall(d.y / len) * 57.29577951308232;
        } else {
            pitch = 0.0f;
        }
        yaw = ST_WRAP360(yaw);
        pitch = ST_WRAP360(pitch + 90.0f);
    }
    if (ST_IS_ZERO(pitch)) {
        pitch = 0.0f;
    }
    len = func_800B1830_B2430(d.y * d.y + len * len);
    out->z = yaw;
    out->x = len;
}

void func_80109D10_1FE6B0_RollCall(void) {
    UnkActor *actor = D_8010A5B0_1FEF50_RollCall;
    u32 i;

    for (i = 0; i < 100; i++, actor++) {
        actor->obj = NULL;
        actor->unk04 = 0;
        actor->unk08 = 0.0f;
        actor->unk0C = 0.0f;
        actor->unk10 = 0.0f;
        actor->unk14 = 0.0f;
        actor->unk18 = 0.0f;
        actor->unk1C = 0.0f;
        actor->unk20[0] = 0;
        actor->unk20[1] = 0;
        actor->unk20[2] = 0;
        actor->unk20[3] = 0;
        actor->unk20[4] = 0;
        actor->unk20[5] = 0;
        actor->unk20[6] = 0;
        actor->unk2E = 0;
        actor->unk30[0] = 0;
        actor->unk30[1] = 0;
        actor->unk30[2] = 0;
        actor->unk30[3] = 0;
        actor->unk38[0] = 0;
        actor->unk38[1] = 0;
        actor->unk38[2] = 0;
        actor->unk38[3] = 0;
    }
}

void func_80109D94_1FE734_RollCall(void) {
    s16 *anim = D_8010A540_1FEEE0_RollCall;
    u32 i;

    for (i = 0; i < 50; i++) {
        *anim++ = -1;
    }
}
