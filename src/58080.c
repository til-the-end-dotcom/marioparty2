#include "common.h"
#include "game/data.h"
#include "game/hmfman.h"
#include "game/window.h"
#include "game/board.h"
#include "game/object.h"
#include "math.h"
#include "game/malloc.h"
#include "game/gamework_data.h"

typedef struct DlgKeyWork {
    /* 0x00 */ s32 *mesTbl;
    /* 0x04 */ s16 winId;
} DlgKeyWork;

typedef struct Name81Slot {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
} Name81Slot;

typedef struct UnkSprPair {
    s16 group;
    s16 sprite;
} UnkSprPair;

void func_8005B518_5C118(s16, s32);
void func_8005C6DC_5D2DC(GW_PLAYER* arg0, s16 arg1);
s32 func_8005C78C_5D38C(GW_PLAYER *, s16);
void func_8005C8A0_5D4A0(s16);
void func_8005C8AC_5D4AC(UnkBoard8 *, s16);
void func_8005C980_5D580(void);
void func_8005DEB0_5EAB0(s32, u8);
UnkBoard8 *func_8005E688_5F288(s32, s32);
s32 func_8005E6E4_5F2E4(UnkBoard8*);
void func_80057724_58324(s32);
void func_80057768_58368(s32, s32, s32);
void func_80057AB0_586B0(s32, s32, s32, s32);
void func_80057DDC_589DC(s32, s32);
s32 func_800445B8_451B8(void *);
void func_80059698_5A298(s32 index);
void func_80059C64_5A864(s32 index);
s32 func_8005A624_5B224(s32, Vec *, f32, s32);
void func_8002C628_2D228(s16, s16, s32);
void func_8005DFE8_5EBE8(s16 playerNo, u32 *arg1, s32 arg2);
void func_80043DF4_449F4(Object *, u8);
s32 func_8005ADB0_5B9B0(s32 arg0);
void func_80058294_58E94(omObjData *);
void func_800585E8_591E8(omObjData *);
void func_80058D18_59918(omObjData *);
void func_8005946C_5A06C(omObjData *func);
UnkBoard8 *func_8005AF48_5BB48(s16);
void func_8005B56C_5C16C(void);
s32 func_80061504_62104(void);
void func_80061518_62118(void);
s16 func_8005D7D4_5E3D4(s16 arg0, s32 arg1);
void func_80061584_62184(void);
void func_80050910_51510(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
s32 func_80025718_26318(s16, s16, s16);
u8 func_80025684_26284(s32);
void func_800505C4_511C4(UnkMBGuideData *arg0, s16 arg1, s16 arg2);
void func_8005B338_5BF38(UnkMBGuideData *arg0);
void func_80056A3C_5763C(s16 arg0);

extern s32 D_800CC754_CD354[6];
extern s32 D_800CC76C_CD36C[6];
extern s32 D_800CC784_CD384[8];
extern s8 D_800CC7A4_CD3A4[8];
extern s8 D_800CC7AC_CD3AC[8];
extern s16 D_800CC7B4_CD3B4[8];
extern s16 D_800CC7BC_CD3BC[8];
extern u16 D_800CC7C4_CD3C4[22][1];
extern UnkMBGuideData *D_800E1CF0_E28F0;
// unknown size
extern u16 D_8010163C_10223C[]; // unknown size
extern s32 D_800CC5F4_CD1F4;
extern s32 D_800CC5F0_CD1F0;
extern omObjData *D_80101178_101D78[32];
extern UnkBoard D_800FDCD8_FE8D8[16];
extern UnkBoard8 *D_800E1CFC_E28FC;
extern s16 D_800E1D00_E2900;
extern s32 D_800CC630_CD230;
extern s16 D_800E1CF6_E28F6;
extern u32 *D_800CC8B8_CD4B8[];
extern const u8 pad[4];
extern Name81Slot D_800FDCDC_FE8DC[];
extern omObjData *D_800CC628_CD228;
extern s32 D_800CC62C_CD22C;
extern UnkSprPair D_800E1BA0_E27A0[16];
extern s32 D_800CC738_CD338[];
extern s8 D_800CCC15_CD815;
extern s32 D_800CC744_CD344[];
extern s32 D_800CC74C_CD34C[];
extern s16 D_800F64B0_F70B0;
extern s16 D_800FD2A6_FDEA6;
extern s16 D_800E1CF4_E28F4;
extern s32 D_800E1CF8_E28F8;
extern u8 D_800CD41D_CE01D;

#include "game/hmfman.h"
#include "game/audio.h"

typedef struct UnkParticleSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ HeapNode *work;
} UnkParticleSlot;

typedef struct UnkMotionSlot {
    /* 0x00 */ void *data;
    /* 0x04 */ s16 motion;
} UnkMotionSlot;

extern UnkParticleSlot D_800E1BE0_E27E0[16];
extern UnkMotionSlot D_800E1C60_E2860[16];
extern s8 D_800E1CE0_E28E0;
extern f32 D_800E1CE4_E28E4;
extern f32 D_800E1CE8_E28E8;
extern u8 D_800CC7F0_CD3F0[];
extern u8 D_800CC7F4_CD3F4[];
extern u8 D_800CC940_CD540[][6];
void func_80059198_59D98(omObjData *obj);
void func_80059A3C_5A63C(omObjData *obj);
void func_80059DC4_5A9C4(omObjData *obj);
s32 func_80059E7C_5AA7C(Vec *, Vec *, f32);
s32 func_8005973C_5A33C(s32, s16, s16, s16);
void func_80020D20_21920(s32);
HeapNode *func_800240C8_24CC8(s32, s16);
void func_80024234_24E34(HeapNode *);
u32 func_800242BC_24EBC(HeapNode *);
s16 func_800244F4_250F4(HeapNode *, s16, f32, f32, f32, s16);
void func_800247EC_253EC(HeapNode *, f32, f32, f32);
s16 func_80025384_25F84(s16, s16, s16, s32);
void func_800256CC_262CC(s16, s16, u8, u8);
void func_800794F0_7A0F0(s8);
void func_800899F4_8A5F4(s16, f32);
void func_80089764_8A364(s16, f32, f32);
void func_800898F0_8A4F0(s16, s16, s16);
void func_8002A4E0_2B0E0(s16, s16, f32, char *, char *, s32);
f32 func_80042BE0_437E0(Vec *);
void func_80052E68_53A68(f32);

extern s32 D_800CC640_CD240[];
extern s32 D_800CC65C_CD25C[];
extern s16 D_800CC668_CD268[];
extern s16 D_800CC66C_CD26C[];
extern s32 *D_800CC6A8_CD2A8[];
extern f32 D_800CC6C4_CD2C4[];
extern s32 D_800CC6E0_CD2E0[];
extern s32 D_800CC6F8_CD2F8[];
extern s32 D_800CC710_CD310[];
extern s32 D_800CC718_CD318[];
extern s32 D_800CC720_CD320[];
extern s32 D_800CC72C_CD32C[];
extern s8 D_800CCC14_CD814;
extern u8 D_800CC8D0_CD4D0[][6];
extern u8 D_800CC908_CD508[][6];
void func_8005ADCC_5B9CC(UnkBoard8 *, s16, s16, s16, s16);
void func_8005DF78_5EB78(void);
void func_8005BF2C_5CB2C(void);
void func_8005C0B8_5CCB8(void);
void *func_8002A9F4_2B5F4(s16, char *);
void func_8003B72C_3C32C(s16, s16, char *, u8, u8);

UnkMBGuideData *func_80050304_50F04(s32 *motions, s32 y);
void func_8005057C_5117C(UnkMBGuideData *arg0);
void func_8008E6CC_8F2CC(s16, s32);
s16 func_8005B8B0_5C4B0(s16);
s16 func_8005B814_5C414(s32, s16);
Process *func_8005B7A8_5C3A8(s16, s32 *);

s16 func_80057480_58080(s16 x, s16 y, s32 w, s32 h) {
    s16 win = func_800888A8_894A8(x, y, w * 11 + 8, h * 14 + 6, 0, 0);
    s32 id = win;

    func_80089B2C_8A72C(id, 200);
    func_8008D88C_8E48C(win);
    func_80089284_89E84(id, 64, 64);
    func_80089A48_8A648(id, 0);
    return win;
}

void func_80057534_58134(s32 win) {
    s32 i;
    f32 scale;

    func_8007959C_7A19C(0x31C);
    func_8008D808_8E408(win, 1);
    func_800898F0_8A4F0(win, 0, 0);
    func_800899F4_8A5F4(win, 180.0f);
    func_80089764_8A364(win, 0.0f, 0.0f);
    for (i = 0; i <= 180; i += 20) {
        HuPrcVSleep();
        func_800899F4_8A5F4(win, 180.0f - i);
        scale = i / 180.0f;
        func_80089764_8A364(win, scale, scale);
    }
    func_8008D808_8E408(win, 0);
}

void func_8005762C_5822C(s32 win) {
    s32 i;
    f32 scale;

    func_8007959C_7A19C(0x31D);
    for (i = 180; i >= 0; i -= 20) {
        HuPrcVSleep();
        func_800899F4_8A5F4(win, (180 - i) * 2);
        scale = i / 180.0f;
        func_80089764_8A364(win, scale, scale);
    }
    func_8008CCA8_8D8A8(win);
    HuPrcSleep(1);
}

void func_800576F8_582F8(s32 arg0) {
    D_800CC5F4_CD1F4 = arg0;
    func_80057724_58324(arg0);
}

s32 func_80057718_58318(void) {
    return D_800CC5F4_CD1F4;
}

void func_80057724_58324(s32 arg0) {
    D_800CC5F0_CD1F0 = arg0;
}

void func_80057730_58330(s32 arg0, s32 arg1) {
    func_80057768_58368(arg0, arg1, 0);
}

void func_8005774C_5834C(s32 arg0, s32 arg1) {
    func_80057768_58368(arg0, arg1, 1);
}

INCLUDE_RODATA("asm/nonmatchings/58080", D_800D2DF0_D39F0);

INCLUDE_RODATA("asm/nonmatchings/58080", D_800D2DF4_D39F4);

INCLUDE_RODATA("asm/nonmatchings/58080", D_800D2DF8_D39F8);

INCLUDE_RODATA("asm/nonmatchings/58080", D_800D2DFC_D39FC);

INCLUDE_RODATA("asm/nonmatchings/58080", D_800D2E00_D3A00);

INCLUDE_RODATA("asm/nonmatchings/58080", D_800D2E04_D3A04);

INCLUDE_RODATA("asm/nonmatchings/58080", D_800D2E08_D3A08);

INCLUDE_RODATA("asm/nonmatchings/58080", D_800D2E10_D3A10);

INCLUDE_RODATA("asm/nonmatchings/58080", D_800D2E18_D3A18);

INCLUDE_RODATA("asm/nonmatchings/58080", D_800D2E20_D3A20);

INCLUDE_RODATA("asm/nonmatchings/58080", D_800D2E28_D3A28);

INCLUDE_RODATA("asm/nonmatchings/58080", D_800D2E30_D3A30);

void func_80057768_58368(s32 arg0, s32 arg1, s32 arg2) {
    s16 sp18[MB_MAX_PLAYERS];
    s32 hasCom = 0;
    u8 sp20[MB_MAX_PLAYERS] = { 1, 2, 4, 8 };
    s32 sp2C;
    s32 i;

    hasCom = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == arg1) {
            if (gPlayers[i].flags & 1) {
                hasCom = 1;
                sp18[gPlayers[i].port] = -0x8000;
            } else {
                func_8008D59C_8E19C(arg0, sp20[gPlayers[i].port]);
                sp18[gPlayers[i].port] = -1;
            }
        } else {
            sp18[gPlayers[i].port] = 0;
        }
    }

    if (hasCom != 0) {
        func_80089284_89E84(arg0, 2, 2);
        func_8008CFD0_8DBD0(sp18[0], sp18[1], sp18[2], sp18[3], D_800CC5F0_CD1F0);
        func_8008CFD0_8DBD0(sp18[0], sp18[1], sp18[2], sp18[3], D_800CC5F0_CD1F0);
        func_8008CFD0_8DBD0(sp18[0], sp18[1], sp18[2], sp18[3], D_800CC5F0_CD1F0);
        func_8008CFD0_8DBD0(sp18[0], sp18[1], sp18[2], sp18[3], D_800CC5F0_CD1F0);
        func_8008CFD0_8DBD0(sp18[0], sp18[1], sp18[2], sp18[3], D_800CC5F0_CD1F0);
        func_8008CFD0_8DBD0(sp18[0], sp18[1], sp18[2], sp18[3], D_800CC5F0_CD1F0);
        func_8008CFD0_8DBD0(sp18[0], sp18[1], sp18[2], sp18[3], D_800CC5F0_CD1F0);
        D_800CC5F0_CD1F0 = D_800CC5F4_CD1F4;
    } else {
        func_8008D07C_8DC7C(sp18[0], sp18[1], sp18[2], sp18[3]);
    }

    if (arg2 == 0) {
        while (func_8008BA30_8C630(arg0) != 0) {
            HuPrcVSleep();
        }
    } else {
        while ((func_8008BA30_8C630(arg0) != 0) && !(func_800892D8_89ED8(arg0) & 0x200)) {
            HuPrcVSleep();
        }
        D_800F920C_F9E0C[arg0].unk20 = 7;
    }
    func_8008D23C_8DE3C();
}

void func_80057A78_58678(s32 arg0, s32 arg1, s32 arg2) {
    func_80057AB0_586B0(arg0, arg1, arg2, 0);
}

void func_80057A94_58694(s32 arg0, s32 arg1, s32 arg2) {
    func_80057AB0_586B0(arg0, arg1, arg2, 1);
}

void func_80057AB0_586B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 sp18[MB_MAX_PLAYERS];
    u8 sp20[MB_MAX_PLAYERS] = { 1, 2, 4, 8 };
    u8 mask;
    s32 i;

    mask = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if ((i == arg1) || (i == arg2)) {
            if (gPlayers[i].flags & 1) {
                sp18[gPlayers[i].port] = -0x8000;
            } else {
                mask |= sp20[gPlayers[i].port];
                sp18[gPlayers[i].port] = -1;
            }
        } else {
            sp18[gPlayers[i].port] = 0;
        }
    }

    if (mask) {
        func_8008D59C_8E19C(arg0, mask);
        func_8008D07C_8DC7C(sp18[0], sp18[1], sp18[2], sp18[3]);
    } else {
        func_80089284_89E84(arg0, 2, 2);
        func_8008CFD0_8DBD0(sp18[0], sp18[1], sp18[2], sp18[3], D_800CC5F0_CD1F0);
        func_8008CFD0_8DBD0(sp18[0], sp18[1], sp18[2], sp18[3], D_800CC5F0_CD1F0);
        func_8008CFD0_8DBD0(sp18[0], sp18[1], sp18[2], sp18[3], D_800CC5F0_CD1F0);
        func_8008CFD0_8DBD0(sp18[0], sp18[1], sp18[2], sp18[3], D_800CC5F0_CD1F0);
        func_8008CFD0_8DBD0(sp18[0], sp18[1], sp18[2], sp18[3], D_800CC5F0_CD1F0);
        func_8008CFD0_8DBD0(sp18[0], sp18[1], sp18[2], sp18[3], D_800CC5F0_CD1F0);
        func_8008CFD0_8DBD0(sp18[0], sp18[1], sp18[2], sp18[3], D_800CC5F0_CD1F0);
        D_800CC5F0_CD1F0 = D_800CC5F4_CD1F4;
    }

    if (arg3 == 0) {
        while (func_8008BA30_8C630(arg0) != 0) {
            HuPrcVSleep();
        }
    } else {
        while ((func_8008BA30_8C630(arg0) != 0) && !(func_800892D8_89ED8(arg0) & 0x200)) {
            HuPrcVSleep();
        }
        D_800F920C_F9E0C[arg0].unk20 = 7;
    }
    func_8008D23C_8DE3C();
}

void func_80057DA4_589A4(s32 arg0) {
    func_80057DDC_589DC(arg0, 0);
}

void func_80057DC0_589C0(s32 arg0) {
    func_80057DDC_589DC(arg0, 1);
}

void func_80057DDC_589DC(s32 arg0, s32 arg1) {
    s16 sp18[MB_MAX_PLAYERS];
    u8 sp20[MB_MAX_PLAYERS] = {1, 2, 4, 8};
    u8 mask;
    s32 i;

    mask = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (!(gPlayers[i].flags & 1)) {
            break;
        }
    }

    if (i == 4) {
        func_80089284_89E84(arg0, 2, 2);
        func_8008CFD0_8DBD0(-0x8000, -0x8000, -0x8000, -0x8000, D_800CC5F0_CD1F0);
        func_8008CFD0_8DBD0(-0x8000, -0x8000, -0x8000, -0x8000, D_800CC5F0_CD1F0);
        func_8008CFD0_8DBD0(-0x8000, -0x8000, -0x8000, -0x8000, D_800CC5F0_CD1F0);
        func_8008CFD0_8DBD0(-0x8000, -0x8000, -0x8000, -0x8000, D_800CC5F0_CD1F0);
        func_8008CFD0_8DBD0(-0x8000, -0x8000, -0x8000, -0x8000, D_800CC5F0_CD1F0);
        func_8008CFD0_8DBD0(-0x8000, -0x8000, -0x8000, -0x8000, D_800CC5F0_CD1F0);
        func_8008CFD0_8DBD0(-0x8000, -0x8000, -0x8000, -0x8000, D_800CC5F0_CD1F0);
        D_800CC5F0_CD1F0 = D_800CC5F4_CD1F4;
        if (arg1 == 0) {
            while (func_8008BA30_8C630(arg0) != 0) {
                HuPrcVSleep();
            }
        } else {
            while ((func_8008BA30_8C630(arg0) != 0) && !(func_800892D8_89ED8(arg0) & 0x200)) {
                HuPrcVSleep();
            }
            D_800F920C_F9E0C[arg0].unk20 = 7;
        }
    } else {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            if (gPlayers[i].flags & 1) {
                sp18[gPlayers[i].port] = 0;
            } else {
                mask |= sp20[gPlayers[i].port];
                sp18[gPlayers[i].port] = -1;
            }
        }
        func_8008D59C_8E19C(arg0, mask);
        func_8008D07C_8DC7C(sp18[0], sp18[1], sp18[2], sp18[3]);
        if (arg1 == 0) {
            while (func_8008BA30_8C630(arg0) != 0) {
                HuPrcVSleep();
            }
        } else {
            while ((func_8008BA30_8C630(arg0) != 0) && !(func_800892D8_89ED8(arg0) & 0x200)) {
                HuPrcVSleep();
            }
            D_800F920C_F9E0C[arg0].unk20 = 7;
        }
    }
    func_8008D23C_8DE3C();
}

void func_8005812C_58D2C(s32 arg0) {
    func_8008D59C_8E19C(arg0, 0xF);
    func_8008D07C_8DC7C(-1, -1, -1, -1);
    while ((func_8008BA30_8C630(arg0)) != 0) {
        HuPrcVSleep();
    }
    func_8008D23C_8DE3C();
}

void func_800581A0_58DA0(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        D_80101178_101D78[i] = NULL;
    }
}

void func_800581D0_58DD0(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        omObjData *obj = D_80101178_101D78[i];

        if (obj == NULL) {
            continue;
        }
        if (obj->func == func_80058294_58E94 || obj->func == func_800585E8_591E8 || obj->func == func_80058D18_59918) {
            if (D_80101178_101D78[i]->stat & 4) {
                D_80101178_101D78[i]->data = NULL;
                omDelObj(D_80101178_101D78[i]);
            }
        }
    }
}

void func_80058294_58E94(omObjData *obj) {
    Object *target = obj->data;

    obj->work[1]--;
    if (target == NULL) {
        if (obj->work[1] == 0) {
            gPlayers[obj->work[0]].player_obj->coords.x = obj->trans.x;
            gPlayers[obj->work[0]].player_obj->coords.y = obj->trans.y;
            gPlayers[obj->work[0]].player_obj->coords.z = obj->trans.z;
            omDelObj(obj);
            return;
        }
        gPlayers[obj->work[0]].player_obj->coords.x += obj->scale.x;
        gPlayers[obj->work[0]].player_obj->coords.y += obj->scale.y;
        gPlayers[obj->work[0]].player_obj->coords.z += obj->scale.z;
        return;
    }
    if (obj->work[1] == 0) {
        target->coords.x = obj->trans.x;
        target->coords.y = obj->trans.y;
        target->coords.z = obj->trans.z;
        obj->data = NULL;
        omDelObj(obj);
        return;
    }
    target->coords.x += obj->scale.x;
    target->coords.y += obj->scale.y;
    target->coords.z += obj->scale.z;
}

omObjData *func_8005845C_5905C(s32 player, Vec *pos, s32 time, Object *target) {
    omObjData *obj = omAddObj(0x1000, 0, 0, -1, func_80058294_58E94);
    s32 i;

    obj->work[0] = player;
    obj->work[1] = time;
    obj->trans.x = pos->x;
    obj->trans.y = pos->y;
    obj->trans.z = pos->z;
    if (target == NULL) {
        obj->scale.x = (pos->x - gPlayers[player].player_obj->coords.x) / time;
        obj->scale.y = (pos->y - gPlayers[player].player_obj->coords.y) / time;
        obj->scale.z = (pos->z - gPlayers[player].player_obj->coords.z) / time;
    } else {
        obj->scale.x = (pos->x - target->coords.x) / time;
        obj->scale.y = (pos->y - target->coords.y) / time;
        obj->scale.z = (pos->z - target->coords.z) / time;
    }
    obj->data = target;
    for (i = 0; i < 32; i++) {
        if (D_80101178_101D78[i] == NULL) {
            D_80101178_101D78[i] = obj;
            break;
        }
    }
    return obj;
}

void func_800585E8_591E8(omObjData *obj) {
    Object *target = obj->data;

    obj->work[1]--;
    if (target == NULL) {
        if (obj->work[1] == 0) {
            gPlayers[obj->work[0]].player_obj->coords.x = obj->trans.x;
            gPlayers[obj->work[0]].player_obj->coords.y = obj->trans.y;
            gPlayers[obj->work[0]].player_obj->coords.z = obj->trans.z;
            omDelObj(obj);
            return;
        }
        gPlayers[obj->work[0]].player_obj->coords.x += obj->scale.x;
        gPlayers[obj->work[0]].player_obj->coords.y += obj->scale.y;
        gPlayers[obj->work[0]].player_obj->coords.z += obj->scale.z;
        gPlayers[obj->work[0]].player_obj->coords.x += sinf(obj->work[1] * 180.0f / obj->work[2] * 0.017453292519943295) * obj->rot.x - sinf((obj->work[1] + 1) * 180.0f / obj->work[2] * 0.017453292519943295) * obj->rot.x;
        gPlayers[obj->work[0]].player_obj->coords.y += sinf(obj->work[1] * 180.0f / obj->work[2] * 0.017453292519943295) * obj->rot.y - sinf((obj->work[1] + 1) * 180.0f / obj->work[2] * 0.017453292519943295) * obj->rot.y;
        gPlayers[obj->work[0]].player_obj->coords.z += sinf(obj->work[1] * 180.0f / obj->work[2] * 0.017453292519943295) * obj->rot.z - sinf((obj->work[1] + 1) * 180.0f / obj->work[2] * 0.017453292519943295) * obj->rot.z;
    } else {
        if (obj->work[1] == 0) {
            target->coords.x = obj->trans.x;
            target->coords.y = obj->trans.y;
            target->coords.z = obj->trans.z;
            obj->data = NULL;
            omDelObj(obj);
            return;
        }
        target->coords.x += obj->scale.x;
        target->coords.y += obj->scale.y;
        target->coords.z += obj->scale.z;
        target->coords.x += sinf(obj->work[1] * 180.0f / obj->work[2] * 0.017453292519943295) * obj->rot.x - sinf((obj->work[1] + 1) * 180.0f / obj->work[2] * 0.017453292519943295) * obj->rot.x;
        target->coords.y += sinf(obj->work[1] * 180.0f / obj->work[2] * 0.017453292519943295) * obj->rot.y - sinf((obj->work[1] + 1) * 180.0f / obj->work[2] * 0.017453292519943295) * obj->rot.y;
        target->coords.z += sinf(obj->work[1] * 180.0f / obj->work[2] * 0.017453292519943295) * obj->rot.z - sinf((obj->work[1] + 1) * 180.0f / obj->work[2] * 0.017453292519943295) * obj->rot.z;
    }
}

omObjData *func_80058B58_59758(s32 target, Vec *pos, s32 time, Vec *rot) {
    s32 player = -1;
    omObjData *obj = omAddObj(0x1000, 0, 0, -1, func_800585E8_591E8);
    s32 i;

    if (target >= 0) {
        player = target;
        target = 0;
        obj->work[0] = player;
    }
    obj->work[1] = time;
    obj->work[2] = time;
    obj->trans.x = pos->x;
    obj->trans.y = pos->y;
    obj->trans.z = pos->z;
    if (target == 0) {
        obj->scale.x = (pos->x - gPlayers[player].player_obj->coords.x) / time;
        obj->scale.y = (pos->y - gPlayers[player].player_obj->coords.y) / time;
        obj->scale.z = (pos->z - gPlayers[player].player_obj->coords.z) / time;
    } else {
        obj->scale.x = (pos->x - ((Object *)target)->coords.x) / time;
        obj->scale.y = (pos->y - ((Object *)target)->coords.y) / time;
        obj->scale.z = (pos->z - ((Object *)target)->coords.z) / time;
    }
    obj->rot.x = rot->x;
    obj->rot.y = rot->y;
    obj->rot.z = rot->z;
    obj->data = (void *)target;
    for (i = 0; i < 32; i++) {
        if (D_80101178_101D78[i] == NULL) {
            D_80101178_101D78[i] = obj;
            break;
        }
    }
    return obj;
}

void func_80058D18_59918(omObjData *obj) {
    Object *target = obj->data;

    obj->work[1]--;
    if (target == NULL) {
        if (obj->work[1] == 0) {
            gPlayers[obj->work[0]].player_obj->rot.x = obj->rot.x;
            gPlayers[obj->work[0]].player_obj->rot.y = obj->rot.y;
            gPlayers[obj->work[0]].player_obj->rot.z = obj->rot.z;
            omDelObj(obj);
            return;
        }
        obj->scale.y += obj->scale.x;
        gPlayers[obj->work[0]].player_obj->rot.x = sinf(obj->scale.y * (M_PI / 180.0));
        gPlayers[obj->work[0]].player_obj->rot.y = 0.0f;
        gPlayers[obj->work[0]].player_obj->rot.z = cosf(obj->scale.y * (M_PI / 180.0));
    } else {
        if (obj->work[1] == 0) {
            target->rot.x = obj->rot.x;
            target->rot.y = obj->rot.y;
            target->rot.z = obj->rot.z;
            obj->data = NULL;
            omDelObj(obj);
            return;
        }
        obj->scale.y += obj->scale.x;
        target->rot.x = sinf(obj->scale.y * (M_PI / 180.0));
        target->rot.y = 0.0f;
        target->rot.z = cosf(obj->scale.y * (M_PI / 180.0));
    }
}

omObjData *func_80058F18_59B18(s32 player, Vec *target, s32 time, Object *model) {
    Vec dir;
    omObjData *obj;
    f32 start;
    f32 end;
    s32 i;

    if (model == NULL) {
        func_80056658_57258(&gPlayers[player].player_obj->coords, target, &dir);
    } else {
        func_80056658_57258(&model->coords, target, &dir);
    }
    obj = omAddObj(0x1000, 0, 0, -1, func_80058D18_59918);
    obj->work[0] = player;
    obj->work[1] = time;
    obj->rot.x = dir.x;
    obj->rot.y = dir.y;
    obj->rot.z = dir.z;
    if (model == NULL) {
        start = func_80042BE0_437E0(&gPlayers[player].player_obj->rot);
        end = func_80042BE0_437E0(&dir);
        if (end < start) {
            if (start - end >= 180.0f) {
                end += 360.0f;
            }
        } else if (end - start >= 180.0f) {
            start += 360.0f;
        }
    } else {
        start = func_80042BE0_437E0(&model->rot);
        end = func_80042BE0_437E0(&dir);
        if (end < start) {
            if (start - end >= 180.0f) {
                end += 360.0f;
            }
        } else if (end - start >= 180.0f) {
            start += 360.0f;
        }
    }
    obj->scale.y = start;
    obj->scale.x = (end - start) / time;
    obj->data = model;
    for (i = 0; i < 32; i++) {
        if (D_80101178_101D78[i] == NULL) {
            D_80101178_101D78[i] = obj;
            break;
        }
    }
    return obj;
}

void func_80059120_59D20(Object *arg0, f32 arg1, f32 arg2) {
    arg0->velocity.y = arg1;
    arg0->velocity.z = arg2;
}

s32 func_8005912C_59D2C(Object *arg0) {
    if (arg0->velocity.z == 0.0f) {
        return 0;
    } else {
        return 1;
    }
}

void func_80059158_59D58(Object *arg0) {
    while (func_8005912C_59D2C(arg0) != 0) {
        HuPrcVSleep();
    }
}

void func_80059198_59D98(omObjData *obj) {
    func_8002A4E0_2B0E0(obj->mdlcnt, obj->mtncnt, sinf(obj->trans.x * 0.017453292519943295) / 2.0f + 0.5f, "030-hata1", "hata2", 0);
    obj->trans.x += 20.0f;
    if (obj->trans.x >= 360.0f) {
        obj->trans.x -= 360.0f;
    }
}

void func_80059254_59E54(s32 model) {
    D_800CC62C_CD22C = (u16)func_80018A98_19698(0xA0075, 0x2AD);
    func_8002A00C_2AC0C(model);
    D_800CC628_CD228 = omAddObj(0x1000, 0, 0, -1, func_80059198_59D98);
    D_800CC628_CD228->trans.x = 0.0f;
    D_800CC628_CD228->mdlcnt = model;
    D_800CC628_CD228->mtncnt = D_800CC62C_CD22C;
    omSetStatBit(D_800CC628_CD228, 0xA0);
}

void func_800592E4_59EE4(void) {
    if (D_800CC628_CD228 != NULL) {
        omDelObj(D_800CC628_CD228);
        D_800CC628_CD228 = NULL;
    }
    if (D_800CC62C_CD22C != -1) {
        func_800283DC_28FDC(D_800CC62C_CD22C);
        D_800CC62C_CD22C = -1;
    }
}

s32 func_80059348_59F48(void) {
    return (u16)func_80018A98_19698(0xA0158, 0x2B9);
}

s32 func_80059370_59F70(void) {
    return (u16)func_80018A98_19698(0xA0155, 0x2A9);
}

void func_80059398_59F98(void) {
}

void func_800593A0_59FA0(s32 arg0, s16 arg1) {
    func_80062CD8_638D8(arg1);
}

void func_800593C0_59FC0(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        D_800FDCDC_FE8DC[i].unk00 = 0;
        D_800FDCDC_FE8DC[i].unk04 = 0;
    }
}

void func_80059400_5A000(void) {
    UnkBoard *temp_s1;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_800FDCD8_FE8D8); i++) {
        temp_s1 = &D_800FDCD8_FE8D8[i];
        if (temp_s1->unk_08 != NULL) {
            omDelObj(temp_s1->unk_08);
            temp_s1->unk_08 = NULL;
        }
    }
}

void func_8005946C_5A06C(omObjData *obj) {
    UnkBoard *entry = &D_800FDCD8_FE8D8[obj->work[0]];

    if (func_80029CE4_2A8E4(entry->unk_04->omObj1->model[0]) == func_80029D0C_2A90C(entry->unk_04->omObj1->model[0])) {
        func_80044530_45130(entry->unk_04, entry->unk_00, 0, 10, entry->unk_02);
        entry->unk_04 = NULL;
        entry->unk_08 = NULL;
        omDelObj(obj);
    }
}

u32 func_80059520_5A120(Object *arg0, s16 arg1, s16 arg2) {
    omObjData *obj;
    UnkBoard *temp_s1;
    s32 i;
    s32 ret;

    for (i = 0; i < ARRAY_COUNT(D_800FDCD8_FE8D8); i++) {
        temp_s1 = &D_800FDCD8_FE8D8[i];
        if (temp_s1->unk_08 == NULL) {
            break;
        }
    }

    if (i != ARRAY_COUNT(D_800FDCD8_FE8D8)) {
        obj = omAddObj(0x2000, 0, 0, -1, func_8005946C_5A06C);
        temp_s1->unk_08 = obj;
        obj->work[0] = i;
        temp_s1->unk_04 = arg0;
        temp_s1->unk_00 = arg1;
        temp_s1->unk_02 = arg2;
        ret = i;
    } else {
        ret = -1;
    }
    return ret;
}

void func_800595E8_5A1E8(Object *arg0, s16 arg1, s32 arg2) {
    func_80044530_45130(arg0, arg1, 0, 0xA, arg2 & 0xFFFF);
}

void func_80059618_5A218(void *arg0) {
    while (!(func_800445B8_451B8(arg0) & 1)) {
        HuPrcVSleep();
    }
}

void func_8005965C_5A25C(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        D_800E1BA0_E27A0[i].group = -1;
        D_800E1BA0_E27A0[i].sprite = -1;
    }
}

void func_80059698_5A298(s32 index) {
    UnkSprPair *entry = &D_800E1BA0_E27A0[index];

    if (entry->group != -1) {
        SprKill(entry->group);
        entry->group = -1;
    }
    if (entry->sprite != -1) {
        SprAnimKill(entry->sprite);
        entry->sprite = -1;
    }
}

void func_80059704_5A304(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        func_80059698_5A298(i);
    }
}

s32 func_8005973C_5A33C(s32 dataNum, s16 prio, s16 x, s16 y) {
    UnkSprPair *entry;
    void *data;
    s32 i;
    s32 ret;

    for (i = 0; i < 16; i++) {
        entry = &D_800E1BA0_E27A0[i];
        if (entry->group == -1) {
            break;
        }
    }
    if (i != 16) {
        entry->group = SprCreate(1, 5);
        data = DataRead(dataNum);
        entry->sprite = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(entry->group, 0, entry->sprite, 0);
        func_8008225C_82E5C(entry->group, 0, 1);
        SprPrioSet(entry->group, 0, prio);
        SprAttrSet(entry->group, 0, 0x1000);
        SprPosSet(entry->group, 0, x, y);
        ret = i;
    } else {
        ret = -1;
    }
    return ret;
}

void func_80059868_5A468(s32 index, s16 x, s16 y) {
    SprPosSet(D_800E1BA0_E27A0[index].group, 0, x, y);
}

void func_800598A4_5A4A4(s32 index, u8 alpha) {
    func_80082488_83088(D_800E1BA0_E27A0[index].group, 0, alpha);
}

void func_800598D4_5A4D4(s32 arg0, f32 x, f32 y) {
    SprScaleSet(D_800E1BA0_E27A0[arg0].group, 0, x, y);
}

void func_80059914_5A514(s32 arg0, s32 attr) {
    SprAttrSet(D_800E1BA0_E27A0[arg0].group, 0, attr);
}

void func_80059944_5A544(s32 arg0, s32 attr) {
    SprAttrReset(D_800E1BA0_E27A0[arg0].group, 0, attr);
}

void func_80059974_5A574(s32 arg0, f32 speed) {
    func_8008221C_82E1C(D_800E1BA0_E27A0[arg0].group, 0, speed);
}

void func_800599AC_5A5AC(s32 arg0, u8 r, u8 g, u8 b) {
    func_80082450_83050(D_800E1BA0_E27A0[arg0].group, 0, r, g, b);
}

void func_800599F0_5A5F0(void) {
    s32 i;

    func_80020D20_21920(32);
    for (i = 0; i < 16; i++) {
        D_800E1BE0_E27E0[i].work = NULL;
        D_800E1BE0_E27E0[i].obj = NULL;
    }
}

void func_80059A3C_5A63C(omObjData *obj) {
    func_800242BC_24EBC(D_800E1BE0_E27E0[obj->work[0]].work);
}

s32 func_80059A68_5A668(s32 dataNum, s16 count) {
    UnkParticleSlot *slot;
    s32 i;

    for (i = 0; i < 16; i++) {
        slot = &D_800E1BE0_E27E0[i];
        if (slot->work == NULL) {
            break;
        }
    }
    if (i == 16) {
        return -1;
    }
        slot->work = func_800240C8_24CC8(dataNum, count);
        slot->obj = omAddObj(0x3000, 0, 0, -1, func_80059A3C_5A63C);
        slot->obj->work[0] = i;
    return i;
}

void func_80059B08_5A708(s32 index, f32 x, f32 y, f32 z, s16 arg4) {
    func_800244F4_250F4(D_800E1BE0_E27E0[index].work, 0, x, y, z, arg4);
}

void func_80059B5C_5A75C(s32 index, s16 arg1, f32 x, f32 y, f32 z, s16 arg5) {
    func_800244F4_250F4(D_800E1BE0_E27E0[index].work, arg1, x, y, z, arg5);
}

void func_80059BA4_5A7A4(s32 index, f32 x, f32 y, f32 z) {
    func_800247EC_253EC(D_800E1BE0_E27E0[index].work, x, y, z);
}

void func_80059BCC_5A7CC(s32 index) {
    UnkParticleSlot *slot = &D_800E1BE0_E27E0[index];

    if (slot->work != NULL) {
        func_80024234_24E34(slot->work);
        slot->work = NULL;
    }
    if (slot->obj != NULL) {
        omDelObj(slot->obj);
        slot->obj = NULL;
    }
}

void func_80059C28_5A828(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        D_800E1C60_E2860[i].data = NULL;
        D_800E1C60_E2860[i].motion = -1;
    }
}

void func_80059C64_5A864(s32 index) {
    UnkMotionSlot *slot = &D_800E1C60_E2860[index];

    if (slot->motion != -1) {
        func_8003E964_3F564(slot->motion);
        slot->motion = -1;
    }
    if (slot->data != NULL) {
        DataClose(slot->data);
        slot->data = NULL;
    }
}

void func_80059CC8_5A8C8(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        func_80059C64_5A864(i);
    }
}

s32 func_80059D00_5A900(s32 dataNum, s32 model, char *name) {
    UnkMotionSlot *slot;
    s32 i;

    for (i = 0; i < 16; i++) {
        slot = &D_800E1C60_E2860[i];
        if (slot->data == NULL) {
            break;
        }
    }
    if (i == 16) {
        return -1;
    }
    slot->data = DataRead(dataNum);
    slot->motion = func_8003D8F0_3E4F0(D_800FC834_FD434[model].hmf, slot->data, 0, name);
    func_80029A8C_2A68C(model);
    return i;
}

void func_80059DC4_5A9C4(omObjData *obj) {
    Vec pos;

    if (obj->mdlcnt == 0) {
        obj->trans.x = obj->rot.x;
        obj->trans.y = obj->rot.y;
        obj->trans.z = obj->rot.z;
    } else {
        obj->trans.x += obj->scale.x;
        obj->trans.y += obj->scale.y;
        obj->trans.z += obj->scale.z;
    }
    pos.x = obj->trans.x;
    pos.y = obj->trans.y;
    pos.z = obj->trans.z;
    func_80053620_54220(&pos);
    if (obj->mdlcnt == 0) {
        omDelObj(obj);
    }
    obj->mdlcnt--;
}

s32 func_80059E7C_5AA7C(Vec *from, Vec *to, f32 speed) {
    omObjData *obj;
    Vec dir;
    Vec step;
    f32 angle;
    f32 time;
    s32 frames;

    dir.x = to->x - from->x;
    dir.y = to->y - from->y;
    dir.z = to->z - from->z;
    angle = func_80042BE0_437E0(&dir) * 0.017453292519943295;
    step.x = sinf(angle) * speed;
    step.y = 0.0f;
    step.z = cosf(angle) * speed;
    time = dir.x / step.x;
    obj = omAddObj(0x5000, 0, 0, -1, func_80059DC4_5A9C4);
    obj->trans.x = from->x;
    obj->trans.y = from->y;
    obj->trans.z = from->z;
    obj->scale.x = step.x;
    obj->scale.y = step.y;
    obj->scale.z = step.z;
    obj->rot.x = to->x;
    obj->rot.y = to->y;
    obj->rot.z = to->z;
    frames = time;
    obj->mdlcnt = frames;
    return frames;
}

s32 func_80059FB4_5ABB4(Vec *from, Vec *to) {
    return func_80059E7C_5AA7C(from, to, 30.0f);
}

s32 func_80059FD0_5ABD0(s32 player) {
    s32 score[4];
    s32 i;
    s32 rank;

    for (i = 0; i < 4; i++) {
        score[i] = gPlayers[i].stars * 1000 + gPlayers[i].coins;
    }
    for (i = 0, rank = 0; i < 4; i++) {
        if (i != player && score[player] < score[i]) {
            rank++;
        }
    }
    return rank;
}

s32 func_8005A084_5AC84(s32 player) {
    return gPlayers[player].stars * 1000 + gPlayers[player].coins;
}

void func_8005A0CC_5ACCC(void) {
    s32 i;

    HuPrcSleep(2);
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (!(gPlayers[i].flags & 1)) {
            break;
        }
    }

    if (i == MB_MAX_PLAYERS) {
        HuPrcSleep(30);
        return;
    }

    while (1) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            if (!(gPlayers[i].flags & 1) &&
                (D_8010163C_10223C[gPlayers[i].port] & (A_BUTTON | B_BUTTON))) {
                break;
            }
        }

        if (i == MB_MAX_PLAYERS) {
            HuPrcVSleep();
        } else {
            break;
        }
    }
}

void func_8005A1D8_5ADD8(void) {
    D_800E1CE0_E28E0 = func_80011308_11F08(D_800FA188_FAD88);
    D_800E1CE4_E28E4 = D_800E1CE0_E28E0;
    D_800E1CE8_E28E8 = D_800E1CE0_E28E0 / 15.0f;
    while (TRUE) {
        D_800E1CE4_E28E4 -= D_800E1CE8_E28E8;
        if (D_800E1CE4_E28E4 <= 0.0f) {
            break;
        }
        func_800794F0_7A0F0(D_800E1CE4_E28E4);
        HuPrcVSleep();
    }
    func_800794F0_7A0F0(0);
}

void func_8005A29C_5AE9C(void) {
    D_800E1CE4_E28E4 = 0.0f;
    D_800E1CE8_E28E8 = D_800E1CE0_E28E0 / 75.0f;
    while (TRUE) {
        D_800E1CE4_E28E4 += D_800E1CE8_E28E8;
        if (D_800E1CE0_E28E0 <= D_800E1CE4_E28E4) {
            break;
        }
        func_800794F0_7A0F0(D_800E1CE4_E28E4);
        HuPrcVSleep();
    }
    func_800794F0_7A0F0(D_800E1CE0_E28E0);
}

s32 func_8005A358_5AF58(f32 arg0) {
    // rand8 returns an unsigned byte
    u8 randomByte1 = rand8();
    u8 randomByte2 = rand8();
    s32 shiftedByte1 = (randomByte1 << 8);

    // Normalize the 16-bit number to the range [0, 1), then multiply by arg0
    s32 scaledRandom = ((randomByte2 | shiftedByte1) / 65536.0f)* arg0;
    
    return scaledRandom;
}

s16 func_8005A3C4_5AFC4(void) {
    s32 index = D_800F8C60.unk_76;

    if (index == -1) {
        index = 6;
    }
    func_8005965C_5A25C();
    if (D_800CC630_CD230 != -1) {
        func_8005A474_5B074();
    }
    D_800CC630_CD230 = func_8005973C_5A33C((&D_800CC630_CD230)[index], 10, 160, 120);
    SprAttrSet(D_800E1BA0_E27A0[D_800CC630_CD230].group, 0, 0x4000);
    return D_800E1BA0_E27A0[D_800CC630_CD230].group;
}

void func_8005A474_5B074(void) {
    func_80059698_5A298(D_800CC630_CD230);
    D_800CC630_CD230 = -1;
    func_80059704_5A304();
}

void func_8005A4A4_5B0A4(void) {
    func_80059914_5A514(D_800CC630_CD230, 0x8000);
}

void func_8005A4C8_5B0C8(void) {
    func_80059944_5A544(D_800CC630_CD230, 0x8000);
}

void func_8005A4EC_5B0EC(s32 player, s32 strength) {
    if (!(gPlayers[player].flags & 1)) {
        switch (strength) {
            case 1:
                func_80079D10_7A910(player, 5, 0, 5);
                break;
            case 2:
                func_80079D10_7A910(player, 2, 3, 10);
                break;
            case 3:
                func_80079D10_7A910(player, 10, 0, 10);
                break;
            case 4:
                func_80079D10_7A910(player, 2, 2, 20);
                break;
            case 5:
                func_80079D10_7A910(player, 20, 0, 20);
                break;
            case 6:
                func_80079D10_7A910(player, 30, 0, 30);
                break;
        }
    }
}

void func_8005A5E0_5B1E0(void) {
}

s32 func_8005A5E8_5B1E8(s32 arg0, Vec *arg1, f32 arg2) {
    return func_8005A624_5B224(arg0, arg1, arg2, arg0 + 0x18);
}

void func_8005A608_5B208(s32 arg0, Vec *arg1, f32 arg2) {
    s32 buf[4];

    func_8005A624_5B224(arg0, arg1, arg2, (s32)buf);
}

s32 func_8005A624_5B224(s32 arg0, Vec *target, f32 speed, s32 arg3) {
    f32 dist = func_800B34B0_B40B0(&((Object *)arg0)->coords, target);

    if (dist == 0.0f) {
        return 1;
    }
    func_80056658_57258(&((Object *)arg0)->coords, target, (Vec *)arg3);
    if (speed <= dist) {
        ((Object *)arg0)->coords.x += speed * ((Vec *)arg3)->x;
        ((Object *)arg0)->coords.y += speed * ((Vec *)arg3)->y;
        ((Object *)arg0)->coords.z += speed * ((Vec *)arg3)->z;
        return 0;
    }
    func_800B3170_B3D70(&((Object *)arg0)->coords, target);
    return 1;
}

Name81Alloc *func_8005A718_5B318(Object *arg0, f32 arg1, s16 arg2, Vec *arg3) {
    Name81Alloc *p = HuMemMemoryAllocPerm(sizeof(Name81Alloc));

    p->unk00 = arg0;
    p->unk04 = arg2;
    p->unk06 = 0;
    p->unk08 = arg1;
    p->unk0C = arg3;
    return p;
}

s32 func_8005A778_5B378(Name81Alloc *p) {
    u16 prev;

    if (func_8005A5E8_5B1E8(p->unk00, &p->unk0C[p->unk06], p->unk08) == 0) {
        return FALSE;
    }
    prev = p->unk06;
    if (++p->unk06 >= p->unk04) {
        p->unk06 = prev;
    }
    return TRUE;
}

s32 func_8005A7E8_5B3E8(Object *obj, Vec *target, f32 speed) {
    Vec dir;
    f32 goal;
    f32 angle;
    f32 diff;

    func_80056658_57258(&obj->coords, target, &dir);
    goal = func_80042BE0_437E0(&dir);
    angle = func_80042BE0_437E0(&obj->rot);
    diff = goal - angle;
    if (fabs(diff) > speed) {
        if (diff < 0.0f) {
            diff += 360.0f;
        }
        if (diff < 180.0f) {
            if (speed < diff) {
                angle += speed;
            } else {
                angle += diff;
            }
        } else {
            if (speed < 360.0f - diff) {
                angle -= speed;
            } else {
                angle -= 360.0f - diff;
            }
        }
    } else {
        angle = goal;
    }
    dir.x = func_800B83C0_B8FC0(angle);
    dir.z = func_800B7890_B8490(angle);
    obj->rot = dir;
    return angle == goal;
}

INCLUDE_ASM("asm/nonmatchings/58080", func_8005A950_5B550);

void func_8005AA48_5B648(Object *obj, s32 arg1, s16 model) {
    func_8002C628_2D228(model, obj->omObj1->model[0], arg1);
    func_800298A4_2A4A4(model, 0x4000, 0x4000);
}

void func_8005AA98_5B698(s16 arg0) {
    func_800298A4_2A4A4(arg0, 0x4000, 0);
}

s16 func_8005AAC0_5B6C0(s16 x, s16 y, s16 w, s16 h) {
    s16 win = func_800888A8_894A8(x, y, w, h, 0, 0);
    s32 id = win;

    func_80089B2C_8A72C(id, 200);
    func_8008D88C_8E48C(win);
    func_80089284_89E84(id, 64, 64);
    func_80089A48_8A648(id, 0);
    return win;
}

void func_8005AB50_5B750(Object *obj, s16 motion, s16 chr, s32 dataNum) {
    obj->omObj1->work[0] = func_80025384_25F84(obj->omObj1->model[0], motion, chr, dataNum);
    obj->omObj1->work[1] = motion;
    obj->omObj1->work[2] = chr;
}

void func_8005ABC0_5B7C0(GW_PLAYER *player, s16 arg1, s16 arg2) {
    s16 chr = player->character;
    Object *obj = player->player_obj;
    s32 r = func_80025718_26318(chr, arg1, arg2);

    if (r != -1) {
        obj->omObj1->work[0] = (u8)func_80025384_25F84(obj->omObj1->model[0], arg1, chr, r);
        obj->omObj1->work[1] = (u8)arg1;
        obj->omObj1->work[2] = (u8)chr;
    }
}

void func_8005AC64_5B864(void) {
}

void func_8005AC6C_5B86C(Object *obj, s32 dataNum) {
    func_8003E8E4_3F4E4(obj->omObj1->work[0]);
    obj->omObj1->work[0] = func_80025684_26284(dataNum);
    func_80025554_26154(obj->omObj1->model[0], obj->omObj1->work[1], obj->omObj1->work[2], obj->omObj1->work[0]);
}

void func_8005ACD0_5B8D0(GW_PLAYER *player, s16 arg1) {
    Object *obj = player->player_obj;
    s32 r = func_80025718_26318((s16)obj->omObj1->work[2], (s16)obj->omObj1->work[1], arg1);

    if (r != -1) {
        func_8003E8E4_3F4E4(obj->omObj1->work[0]);
        obj->omObj1->work[0] = func_80025684_26284(r);
        func_80025554_26154(obj->omObj1->model[0], obj->omObj1->work[1], obj->omObj1->work[2], obj->omObj1->work[0]);
    }
}

void func_8005AD58_5B958(Object *obj) {
    func_800256CC_262CC(obj->omObj1->work[1], obj->omObj1->work[2], 1, 1);
}

void func_8005AD84_5B984(Object *obj) {
    func_800256CC_262CC(obj->omObj1->work[1], obj->omObj1->work[2], 1, 0);
}

s32 func_8005ADB0_5B9B0(s32 messageId) {
    if (D_800E1CF8_E28F8 != 0) {
        return messageId - 0x28B;
    }
    return messageId;
}

void func_8005ADCC_5B9CC(UnkBoard8 *board, s16 index, s16 value, s16 x, s16 y) {
    void *data = DataRead(0xA00CB);
    s32 i;
    u8 c;

    sprintf(D_80101080_101C80, "%2d", value);
    for (i = 0; i < 2; i++) {
        c = D_80101080_101C80[i];
        if (c != ' ') {
            board->model[index] = SprAnimRead(data);
            SprAnimSet(board->spriteGroup, index, board->model[index], c - '0');
            SprPrioSet(board->spriteGroup, index, 7);
            SprAttrSet(board->spriteGroup, index, 0x01001000);
            SprPosSet(board->spriteGroup, index, x, y);
            func_800824B4_830B4(board->spriteGroup, index, 0xFF, 0xFF, 0xFF, 0xFF);
            index++;
        }
        x += 16;
    }
    DataClose(data);
}

UnkBoard8 *func_8005AF48_5BB48(s16 arg0) {
    UnkBoard8 *board = func_8005E688_5F288(7, 0);
    void *data;

    data = DataRead(D_800CC65C_CD25C[GwSystem.current_game_length]);
    board->model[0] = SprAnimRead(data);
    SprAnimSet(board->spriteGroup, 0, board->model[0], 0);
    SprPrioSet(board->spriteGroup, 0, 7);
    SprAttrSet(board->spriteGroup, 0, 0x1000);
    SprPosSet(board->spriteGroup, 0, 160, D_800CC668_CD268[arg0]);
    func_800824B4_830B4(board->spriteGroup, 0, 0xFF, 0xFF, 0xFF, 0xFF);
    DataClose(data);
    data = DataRead(0xA00C9);
    board->model[1] = SprAnimRead(data);
    SprAnimSet(board->spriteGroup, 1, board->model[1], 0);
    SprPrioSet(board->spriteGroup, 1, 7);
    SprAttrSet(board->spriteGroup, 1, 0x1000);
    SprPosSet(board->spriteGroup, 1, 140, D_800CC66C_CD26C[arg0]);
    func_800824B4_830B4(board->spriteGroup, 1, 0xFF, 0xFF, 0xFF, 0xFF);
    DataClose(data);
    switch (GwSystem.current_game_length) {
        case 0:
            func_8005ADCC_5B9CC(board, 2, GwSystem.total_turns, 173, D_800CC668_CD268[arg0]);
            break;
        case 1:
            func_8005ADCC_5B9CC(board, 2, GwSystem.total_turns, 202, D_800CC668_CD268[arg0]);
            break;
        case 2:
            func_8005ADCC_5B9CC(board, 2, GwSystem.total_turns, 173, D_800CC668_CD268[arg0]);
            break;
    }
    func_8005ADCC_5B9CC(board, 4, GwSystem.current_turn, 182, D_800CC66C_CD26C[arg0]);
    data = DataRead(D_800CC640_CD240[GwSystem.current_board_index]);
    board->model[6] = SprAnimRead(data);
    SprAnimSet(board->spriteGroup, 6, board->model[6], 0);
    SprPrioSet(board->spriteGroup, 6, 7);
    SprAttrSet(board->spriteGroup, 6, 0x1000);
    SprPosSet(board->spriteGroup, 6, 160, 60);
    DataClose(data);
    return board;
}

void func_8005B248_5BE48(UnkBoard8* arg0) {
    func_8005E6E4_5F2E4(arg0);
}

s16 func_8005B264_5BE64(s32 arg0) {
    Unk3* temp_s2;
    Unk3* temp_s3;
    s16 var_s0;
    UnkBoard8* temp_s1;

    temp_s3 = func_8004CC7C_4D87C(9, 0xAE, 0);
    temp_s2 = func_8004CC7C_4D87C(5, 0xBC, 0);
    temp_s1 = func_8005AF48_5BB48(0);
    HuPrcVSleep();

    while (1) {
        HuPrcVSleep();
        if (D_8010163C_10223C[arg0] & 0x8000) {
            var_s0 = 4;
            break;
        } else if (D_8010163C_10223C[arg0] & 0x1000) {
            var_s0 = 0;
            break;
        }       
    }

    func_8005B248_5BE48(temp_s1);
    func_8004CD70_4D970(temp_s3);
    func_8004CD70_4D970(temp_s2);
    return var_s0;
}

void func_8005B338_5BF38(UnkMBGuideData *guide) {
    f32 *attr;

    if (GwSystem.current_board_index == 1 || GwSystem.current_board_index == 2) {
        func_8003B72C_3C32C(guide->obj->omObj1->model[0], func_80029E14_2AA14(guide->obj->omObj1->model[0]), "c100_1-atama", 'L', 'E');
        func_8003B72C_3C32C(guide->obj->omObj1->model[0], func_80029E14_2AA14(guide->obj->omObj1->model[0]), "c100_1-atama", 'L', 'F');
        attr = func_8002A9F4_2B5F4(guide->obj->omObj1->model[0], "c100_1-atama");
        attr[4] = 0.0f;
        attr[5] = -30.0f;
    }
}

void func_8005B424_5C024(UnkMBGuideData *arg0, s16 arg1) {
    s32 i;
    Object *obj;
    s16 step;
    s16 pos = arg0->spriteGroup;

    obj = arg0->obj;
    obj->velocity.y = 4.0f;
    obj->velocity.z = -0.5f;
    step = (arg1 - pos) / 14;

    for (i = 0; i < 14; i++) {
        pos = arg0->spriteGroup;
        func_800505C4_511C4(arg0, pos + step, 8);
        HuPrcVSleep();
    }
    func_800505C4_511C4(arg0, arg1, 8);
    func_80044494_45094(arg0->obj, 0, 2);
    func_8005B338_5BF38(arg0);
}

void func_8005B518_5C118(s16 arg0, s32 arg1) {
    func_8008AD44_8B944(arg0);
    func_800890CC_89CCC(arg0, func_8005ADB0_5B9B0(arg1), -1, -1);
}

void func_8005B56C_5C16C(void) {
    GW_SYSTEM *system;
    DlgKeyWork *work = HuPrcCurrentGet()->user_data;
    s32 *mesTbl = work->mesTbl;
    s16 win = work->winId;
    s16 cur = -1;
    s16 sel;
    s32 i;
    s32 mess;

    system = &GwSystem;
    while (TRUE) {
        sel = func_8008D894_8E494(win);
        if (sel != cur && sel != -1) {
            cur = sel;
            switch (mesTbl[sel]) {
                case 0x509:
                    for (i = 0; i < 4; i++) {
                        if (gPlayers[i].flags & 1) {
                            func_80089308_89F08(D_800E1CF0_E28F0->amount, func_8005ADB0_5B9B0(0x50B), i);
                        } else {
                            func_80089308_89F08(D_800E1CF0_E28F0->amount, func_8005ADB0_5B9B0(0x50A), i);
                        }
                    }
                    break;
                case 0x50C:
                    func_80089308_89F08(D_800E1CF0_E28F0->amount, func_8005ADB0_5B9B0((system->unk_25 == 0) ? 0x50D : 0x50E), 0);
                    break;
                case 0x50F:
                    switch (system->unk_26) {
                        case 0:
                            func_80089308_89F08(D_800E1CF0_E28F0->amount, func_8005ADB0_5B9B0(0x510), 0);
                            break;
                        case 2:
                            func_80089308_89F08(D_800E1CF0_E28F0->amount, func_8005ADB0_5B9B0(0x512), 0);
                            break;
                        case 1:
                            func_80089308_89F08(D_800E1CF0_E28F0->amount, func_8005ADB0_5B9B0(0x511), 0);
                            break;
                    }
                    break;
                case 0x513:
                    switch (system->unk_24[0]) {
                        case 0:
                            func_80089308_89F08(D_800E1CF0_E28F0->amount, func_8005ADB0_5B9B0(0x514), 0);
                            break;
                        case 2:
                            func_80089308_89F08(D_800E1CF0_E28F0->amount, func_8005ADB0_5B9B0(0x516), 0);
                            break;
                        case 1:
                            func_80089308_89F08(D_800E1CF0_E28F0->amount, func_8005ADB0_5B9B0(0x515), 0);
                            break;
                    }
                    break;
            }
            func_8005B518_5C118(D_800E1CF0_E28F0->amount, mesTbl[cur]);
        }
        HuPrcVSleep();
    }
}

Process *func_8005B7A8_5C3A8(s16 winId, s32 *mesTbl) {
    Process *process;
    DlgKeyWork *work;

    process = omAddPrcObj(func_8005B56C_5C16C, 0x1005, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, sizeof(DlgKeyWork));
    process->user_data = work;
    work->mesTbl = mesTbl;
    work->winId = winId;
    return process;
}

s16 func_8005B814_5C414(s32 arg0, s16 arg1) {
    s16 sp18[2];
    s16 temp_v0;

    func_8008DACC_8E6CC(1, sp18, arg0);
    temp_v0 = func_800888A8_894A8(0xA0 - sp18[0] / 2, arg1, sp18[0], sp18[1], 0, 0);
    func_800890CC_89CCC(temp_v0, arg0, -1, -1);
    return temp_v0;
}

s16 func_8005B8B0_5C4B0(s16 arg0) {
    s16 stat;
    s16 id;

    stat = 0;
    id = D_800F920C_F9E0C->unk64;
    while (D_800F920C_F9E0C[id].unk64 != -1) {
        if (id != arg0 && (D_800F920C_F9E0C[id].unk_38 & 0x40)) {
            stat |= (u8)D_800F920C_F9E0C[id].unk20;
        }
        id = D_800F920C_F9E0C[id].unk64;
    }
    return stat;
}

s32 func_8005B9A0_5C5A0(s32 arg0) {
    u8 name[8];
    u8 name2[8];
    UnkBoard8 *board;
    Process *process;
    void *data;
    s16 ret;
    s16 win;
    s16 choice;
    u8 wait;

    ret = 0;
    win = -1;
    process = NULL;
    board = NULL;
    wait = 0;
    if (D_800E1CF6_E28F6 == 0) {
        board = func_8005E688_5F288(2, 0);
        data = DataRead(0xA01C4);
        board->model[0] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(board->spriteGroup, 0, board->model[0], 0);
        SprPrioSet(board->spriteGroup, 0, 8);
        SprAttrSet(board->spriteGroup, 0, 0x1000);
        SprPosSet(board->spriteGroup, 0, 158, 95);
        func_80082450_83050(board->spriteGroup, 0, 0, 0, 0xFF);
        data = DataRead(0xA01C5);
        board->model[1] = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(board->spriteGroup, 1, board->model[1], 0);
        SprPrioSet(board->spriteGroup, 1, 7);
        SprAttrSet(board->spriteGroup, 1, 0x1000);
        SprPosSet(board->spriteGroup, 1, 158, 95);
        win = func_8005B814_5C414(func_8005ADB0_5B9B0(0x508), 50);
        func_80089A7C_8A67C(win, 5);
        func_80089B2C_8A72C(win, 0);
        if (_CheckFlag(0xD) != 0) {
            name[0] = 1;
        } else {
            name[0] = 8;
        }
        name[1] = 0;
        func_80089308_89F08(win, (u32)name, 0);
        if (func_8005B8B0_5C4B0(win) != 0) {
            name2[0] = 1;
        } else {
            name2[0] = 8;
        }
        name2[1] = 0;
        func_80089308_89F08(win, (u32)name2, 1);
        func_800890CC_89CCC(win, func_8005ADB0_5B9B0(0x508), -1, -1);
        func_80089A48_8A648(win, 0);
        while (func_8008BA30_8C630(win) != 0) {
            HuPrcVSleep();
        }
        if (D_800E1CF0_E28F0 == NULL) {
            HuPrcVSleep();
            D_800E1CF0_E28F0 = func_80050304_50F04(D_800CC6A8_CD2A8[GwSystem.current_board_index], 8);
            D_800E1CF0_E28F0->obj->rot.x = func_800B83C0_B8FC0(D_800CC6C4_CD2C4[GwSystem.current_board_index]);
            D_800E1CF0_E28F0->obj->rot.z = func_800B7890_B8490(D_800CC6C4_CD2C4[GwSystem.current_board_index]);
            func_800B3160_B3D60(&D_800E1CF0_E28F0->obj->scale, 1.0f, 1.0f, 1.0f);
            func_8005B338_5BF38(D_800E1CF0_E28F0);
            func_80043DAC_449AC(D_800E1CF0_E28F0->obj);
            func_800298A4_2A4A4(D_800E1CF0_E28F0->obj->omObj1->model[0], 0x8000, 0x8000);
            D_800E1CF0_E28F0->obj->flags |= 0x10;
            func_800505C4_511C4(D_800E1CF0_E28F0, 260, 8);
            func_8005B424_5C024(D_800E1CF0_E28F0, 105);
            func_8008E6CC_8F2CC(D_800E1CF0_E28F0->amount, 5);
            func_8008E2DC_8EEDC(D_800E1CF0_E28F0->amount, 1);
        }
        if (_CheckFlag(0xD) == 0) {
            process = func_8005B7A8_5C3A8(win, D_800CC6E0_CD2E0);
        } else {
            process = func_8005B7A8_5C3A8(win, D_800CC6F8_CD2F8);
        }
        func_8008D59C_8E19C(win, 1 << arg0);
        if (_CheckFlag(0xD) != 0) {
            func_8008D854_8E454(win, 3);
        }
        if (name2[0] == 1) {
            func_8008D854_8E454(win, 0);
        }
        choice = func_8008BB48_8C748(win, D_800E1CF4_E28F4, 0);
        if (choice >= 0) {
            D_800E1CF4_E28F4 = choice;
        }
        switch (choice) {
            case 0:
                ret = 2;
                break;
            case 1:
                ret = 5;
                break;
            case 2:
                ret = 7;
                break;
            case 3:
                ret = 6;
                break;
            case 4:
                ret = 8;
                break;
            default:
                ret = 1;
                break;
        }
        if (ret != 1) {
            func_8005E6E4_5F2E4(board);
            board = NULL;
        }
    }
    switch (ret) {
        case 0:
        case 1:
            if (D_800E1CF0_E28F0 != NULL) {
                func_8008E4D0_8F0D0(D_800E1CF0_E28F0->amount, 1);
                func_8005B424_5C024(D_800E1CF0_E28F0, 260);
                func_8005057C_5117C(D_800E1CF0_E28F0);
                D_800E1CF0_E28F0 = NULL;
                if (board != NULL) {
                    func_8005E6E4_5F2E4(board);
                }
                wait = 1;
            }
            break;
    }
    if (process != NULL) {
        omDelPrcObj(process);
    }
    if (win != -1) {
        func_8008CCA8_8D8A8(win);
    }
    if (wait) {
        HuPrcSleep(5);
    }
    return ret;
}

void func_8005BF2C_5CB2C(void) {
    void *data;

    D_800E1CFC_E28FC = func_8005E688_5F288(2, 0);
    data = DataRead(0xA01C6);
    D_800E1CFC_E28FC->model[0] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(D_800E1CFC_E28FC->spriteGroup, 0, D_800E1CFC_E28FC->model[0], 0);
    SprPrioSet(D_800E1CFC_E28FC->spriteGroup, 0, 8);
    SprAttrSet(D_800E1CFC_E28FC->spriteGroup, 0, 0x1000);
    SprPosSet(D_800E1CFC_E28FC->spriteGroup, 0, 158, 100);
    func_80082450_83050(D_800E1CFC_E28FC->spriteGroup, 0, 0, 0, 0xFF);
    data = DataRead(0xA01C7);
    D_800E1CFC_E28FC->model[1] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(D_800E1CFC_E28FC->spriteGroup, 1, D_800E1CFC_E28FC->model[1], 0);
    SprPrioSet(D_800E1CFC_E28FC->spriteGroup, 1, 7);
    SprAttrSet(D_800E1CFC_E28FC->spriteGroup, 1, 0x1000);
    SprPosSet(D_800E1CFC_E28FC->spriteGroup, 1, 158, 100);
}

void func_8005C0B8_5CCB8(void) {
    func_8005E6E4_5F2E4(D_800E1CFC_E28FC);
}

INCLUDE_ASM("asm/nonmatchings/58080", func_8005C0D8_5CCD8);

s32 func_8005C24C_5CE4C(s32 arg0) {
    GW_SYSTEM *system = &GwSystem;
    Process *process;
    s16 win;
    s16 choice;

    func_8005BF2C_5CB2C();
    win = func_8005B814_5C414(func_8005ADB0_5B9B0(0x523), 0x46);
    func_80089A7C_8A67C(win, 5);
    func_80089B2C_8A72C(win, 0);
    func_800890CC_89CCC(win, func_8005ADB0_5B9B0(0x523), -1, -1);
    func_80089A48_8A648(win, 0);
    while (func_8008BA30_8C630(win) != 0) {
        HuPrcVSleep();
    }
    if (_CheckFlag(0x40) != 0) {
        process = func_8005B7A8_5C3A8(win, D_800CC72C_CD32C);
    } else {
        process = func_8005B7A8_5C3A8(win, D_800CC720_CD320);
    }
    func_8008D59C_8E19C(win, 1 << arg0);
    choice = func_8008BB48_8C748(win, system->unk_24[0], 0);
    if (choice >= 0) {
        system->unk_24[0] = choice;
    }
    omDelPrcObj(process);
    func_8008CCA8_8D8A8(win);
    func_8005C0B8_5CCB8();
    return 4;
}

s32 func_8005C3B0_5CFB0(s32 arg0) {
    GW_SYSTEM *system = &GwSystem;
    Process *process;
    s16 win;
    s16 choice;

    func_8005BF2C_5CB2C();
    win = func_8005B814_5C414(func_8005ADB0_5B9B0(0x521), 0x46);
    func_80089A7C_8A67C(win, 5);
    func_80089B2C_8A72C(win, 0);
    func_800890CC_89CCC(win, func_8005ADB0_5B9B0(0x521), -1, -1);
    func_80089A48_8A648(win, 0);
    while (func_8008BA30_8C630(win) != 0) {
        HuPrcVSleep();
    }
    process = func_8005B7A8_5C3A8(win, D_800CC738_CD338);
    func_8008D59C_8E19C(win, 1 << arg0);
    choice = func_8008BB48_8C748(win, system->unk_26, 0);
    if (choice >= 0) {
        system->unk_26 = D_800CCC15_CD815 = choice;
        func_80056A3C_5763C(system->unk_26);
    }
    omDelPrcObj(process);
    func_8008CCA8_8D8A8(win);
    func_8005C0B8_5CCB8();
    return 4;
}

s32 func_8005C508_5D108(s32 arg0) {
    Process *process;
    s16 win;
    s16 choice;

    func_8005BF2C_5CB2C();
    win = func_8005B814_5C414(func_8005ADB0_5B9B0(0x527), 0x46);
    func_80089A7C_8A67C(win, 5);
    func_80089B2C_8A72C(win, 0);
    func_800890CC_89CCC(win, func_8005ADB0_5B9B0(0x527), -1, -1);
    func_80089A48_8A648(win, 0);
    while (func_8008BA30_8C630(win) != 0) {
        HuPrcVSleep();
    }
    if (_CheckFlag(0xD) == 0) {
        process = func_8005B7A8_5C3A8(win, D_800CC744_CD344);
    } else {
        process = func_8005B7A8_5C3A8(win, D_800CC74C_CD34C);
    }
    func_8008D59C_8E19C(win, 1 << arg0);
    choice = func_8008BB48_8C748(win, 0, 0);
    if (choice == 1) {
        D_800E1CF6_E28F6 = 1;
    }
    omDelPrcObj(process);
    func_8008CCA8_8D8A8(win);
    func_8005C0B8_5CCB8();
    return 4;
}

s32 func_8005C670_5D270(s16 arg0) {
    GW_PLAYER* player;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        player = BoardPlayerGet(i);
        if (!(player->flags & 1)) {
            if (player->port == arg0) {
                return 1;
            }
        }
    }
    return 0;
}

void func_8005C6DC_5D2DC(GW_PLAYER* arg0, s16 arg1) {
    GW_PLAYER* player;
    s32 i;
    u8 pad;

    pad = arg0->port;
    if (arg1 < 4) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            player = BoardPlayerGet(i);
            if (player->port != arg1) {
                continue;
            }
            player->port = pad;
            arg0->port = arg1;
            arg0->flags &= ~1;
            return;
        }        
    } else {
        arg0->flags |= 1;
    }
}

s32 func_8005C78C_5D38C(GW_PLAYER *arg0, s16 arg1) {
    s32 count;
    s32 port;
    u32 i;

    if (func_8005DCA0_5E8A0(arg0->turn) != 0) {
        count = 4;
        if (arg1 > 0) {
            port = 0;
        } else {
            port = 3;
        }
        for (; count != 0; count--) {
            if ((func_8005C670_5D270(port) == 0) &&
                (HuGetPadInserted(port) != 0)) {
                return port;
            }
            port += arg1;
        }
        return 4;
    }

    //TODO: reg alloc hack
    port = (arg1 - 1) >= 0;
    if (port) {
        i = arg0->port + 1;
    } else {
        i = arg0->port - 1;
    }
    
    for (; i < 4; i += arg1) {
        if ((func_8005C670_5D270(i) == 0)) {
            if (HuGetPadInserted(i) != 0) {
                return i;
            }
            
        }
    }
    return 4;
}

void func_8005C8A0_5D4A0(s16 arg0) {
    D_800E1D00_E2900 = arg0;
}

void func_8005C8AC_5D4AC(UnkBoard8 *arg0, s16 i) {
    SprPosSet(arg0->spriteGroup, 0, D_800CC7B4_CD3B4[i] - 44, D_800CC7BC_CD3BC[i] - 4);
    SprPosSet(arg0->spriteGroup, 1, D_800CC7B4_CD3B4[i] + 35, D_800CC7BC_CD3BC[i] + 16);
    SprPosSet(arg0->spriteGroup, 2, D_800CC7B4_CD3B4[i] - 35, D_800CC7BC_CD3BC[i] + 16);
}

void func_8005C980_5D580(void) {
    f32 var_f20;
    s32 var_v0;
    UnkBoard8* temp_s1;

    temp_s1 = HuPrcCurrentGet()->user_data;
    var_f20 = 0.0f;
    while (1) {
        HuPrcVSleep();
        if (D_800E1D00_E2900 != 0) {
            var_v0 = (s16) (func_800B83C0_B8FC0(var_f20) * 255.0f); //TODO: s16 cast
            if (var_v0 < 0) {
                var_v0 = -var_v0;
            }
            var_f20 += 6.0f;
            if (var_f20 > 360.0f) {
                var_f20 -= 360.0f;
            }
            func_800824B4_830B4(temp_s1->spriteGroup, 1, 0xFFU, var_v0, 0, 0x255);
            func_800824B4_830B4(temp_s1->spriteGroup, 2, 0xFFU, var_v0, 0, 0x255);
            SprAttrReset(temp_s1->spriteGroup, 1, 0x8000);
            SprAttrReset(temp_s1->spriteGroup, 2, 0x8000);
        } else {
            var_f20 = 0.0f;
            SprAttrSet(temp_s1->spriteGroup, 1, 0x8000);
            SprAttrSet(temp_s1->spriteGroup, 2, 0x8000);
        }
    }
}

s32 func_8005CAD0_5D6D0(s32 arg0) {
    u16 sp1E;
    UnkBoard8 *boardPlayer1;
    UnkBoard8 *boardPlayer2;
    UnkBoard8* boardPlayer3;
    UnkBoard8* boardPlayer4;
    GW_PLAYER* tempBoardPlayer;
    Process* process;
    s32 sp3C;
    s16 var_a0_2;
    s32 i;
    s32 var_v0;
    s32 var_s1;
    void** mainFSData;

    sp3C = 0;
    sp1E = 0;
    for (i = 0; i < 4; i++) {
        if (func_8005DCA0_5E8A0(i) == 0 && gPlayers[i].port == arg0) {
            sp1E = i;
            break;
        }
    }
    boardPlayer1 = func_8005E688_5F288(8, 0);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            mainFSData = DataRead(0xA01C8);
            boardPlayer1->model[0] = SprAnimRead(mainFSData);
            DataClose(mainFSData);
            mainFSData = DataRead(0xA01C9);
            boardPlayer1->model[4] = SprAnimRead(mainFSData);
            DataClose(mainFSData);
        }
        SprAnimSet(boardPlayer1->spriteGroup, i, boardPlayer1->model[0], 0);
        SprPrioSet(boardPlayer1->spriteGroup, i, 8);
        SprAttrSet(boardPlayer1->spriteGroup, i, 0x1000U);
        SprPosSet(boardPlayer1->spriteGroup, i, D_800CC7B4_CD3B4[i], D_800CC7BC_CD3BC[i]);
        func_80082450_83050(boardPlayer1->spriteGroup, i, 0, 0, 0xFF);
        SprAnimSet(boardPlayer1->spriteGroup, i + 4, boardPlayer1->model[4], 0);
        SprPrioSet(boardPlayer1->spriteGroup, i + 4, 8);
        SprAttrSet(boardPlayer1->spriteGroup, i + 4, 0x1000U);
        SprPosSet(boardPlayer1->spriteGroup, i + 4, D_800CC7B4_CD3B4[i], D_800CC7BC_CD3BC[i]);
    }
    boardPlayer2 = func_8005E688_5F288(8, 0);
    for (i = 0; i < 4; i++) {
        tempBoardPlayer = BoardPlayerGet(i);
        mainFSData = DataRead(D_800CC754_CD354[tempBoardPlayer->character]);
        boardPlayer2->model[i] = SprAnimRead(mainFSData);
        SprAnimSet(boardPlayer2->spriteGroup, i, boardPlayer2->model[i], 0);
        SprPrioSet(boardPlayer2->spriteGroup, i, 7);
        SprAttrSet(boardPlayer2->spriteGroup, i, 0x1000U);
        SprPosSet(boardPlayer2->spriteGroup, i, D_800CC7B4_CD3B4[i], D_800CC7BC_CD3BC[i] - 0x17);
        DataClose(mainFSData);
        mainFSData = DataRead(D_800CC76C_CD36C[tempBoardPlayer->character]);
        boardPlayer2->model[i + 4] = SprAnimRead(mainFSData);
        SprAnimSet(boardPlayer2->spriteGroup, i + 4, boardPlayer2->model[i + 4], 0);
        SprPrioSet(boardPlayer2->spriteGroup, i + 4, 7);
        SprAttrSet(boardPlayer2->spriteGroup, i + 4, 0x1000U);
        SprPosSet(boardPlayer2->spriteGroup, i + 4, D_800CC7B4_CD3B4[i], D_800CC7BC_CD3BC[i] - 7);
        DataClose(mainFSData);
    }
    boardPlayer3 = func_8005E688_5F288(8, 0);
    for (i = 0; i < 8; i++) {
        mainFSData = DataRead(D_800CC784_CD384[i]);
        boardPlayer3->model[i] = SprAnimRead(mainFSData);
        DataClose(mainFSData);
    }
    for (i = 0; i < 4; i++) {
        if (func_8005DCA0_5E8A0(i) != 0) {
            SprAnimSet(boardPlayer3->spriteGroup, i, boardPlayer3->model[D_800CC7AC_CD3AC[gPlayers[i].cpu_difficulty2 * 2]], 0);
            SprAnimSet(boardPlayer3->spriteGroup, (i + 4), boardPlayer3->model[D_800CC7AC_CD3AC[(gPlayers[i].cpu_difficulty2 * 2) + 1]], 0);
            SprPosSet(boardPlayer3->spriteGroup, i, D_800CC7B4_CD3B4[i], D_800CC7BC_CD3BC[i] + 8);
        } else {
            SprAnimSet(boardPlayer3->spriteGroup, i, boardPlayer3->model[D_800CC7A4_CD3A4[gPlayers[i].port * 2]], 0);
            SprAnimSet(boardPlayer3->spriteGroup, i + 4, boardPlayer3->model[D_800CC7A4_CD3A4[gPlayers[i].port * 2]], 0);
            SprPosSet(boardPlayer3->spriteGroup, i, D_800CC7B4_CD3B4[i], D_800CC7BC_CD3BC[i] + 0x10);
            SprAttrSet(boardPlayer3->spriteGroup, i + 4, 0x8000U);
        }
        SprPrioSet(boardPlayer3->spriteGroup, i, 7);
        SprAttrSet(boardPlayer3->spriteGroup, i, 0x01001000U);
        SprPrioSet(boardPlayer3->spriteGroup, i + 4, 7);
        SprAttrSet(boardPlayer3->spriteGroup, i + 4, 0x01001000U);
        SprPosSet(boardPlayer3->spriteGroup, i + 4, D_800CC7B4_CD3B4[i], D_800CC7BC_CD3BC[i] + 0x18);
    }
    boardPlayer4 = func_8005E688_5F288(3, 0);
    mainFSData = DataRead(0xA001B);
    boardPlayer4->model[0] = SprAnimRead(mainFSData);
    SprAnimSet(boardPlayer4->spriteGroup, 0, boardPlayer4->model[0], 0);
    SprAttrSet(boardPlayer4->spriteGroup, 0, 0x1808U);
    SprPrioSet(boardPlayer4->spriteGroup, 0, 8);
    SprScaleSet(boardPlayer4->spriteGroup, 0, 0.5f, 0.5f);
    DataClose(mainFSData);
    mainFSData = DataRead(0xA01DF);
    boardPlayer4->model[1] = SprAnimRead(mainFSData);
    SprAnimSet(boardPlayer4->spriteGroup, 1, boardPlayer4->model[1], 0);
    SprAttrSet(boardPlayer4->spriteGroup, 1, 0x9808U);
    SprPrioSet(boardPlayer4->spriteGroup, 1, 8);
    func_800824B4_830B4(boardPlayer4->spriteGroup, 1, 0xFF, 0, 0, 0x80);
    DataClose(mainFSData);
    mainFSData = DataRead(0xA01DE);
    boardPlayer4->model[2] = SprAnimRead(mainFSData);
    SprAnimSet(boardPlayer4->spriteGroup, 2, boardPlayer4->model[2], 0);
    SprAttrSet(boardPlayer4->spriteGroup, 2, 0x9808U);
    SprPrioSet(boardPlayer4->spriteGroup, 2, 8);
    func_800824B4_830B4(boardPlayer4->spriteGroup, 2, 0xFF, 0, 0, 0x80);
    DataClose(mainFSData);
    func_8005C8AC_5D4AC(boardPlayer4, sp1E);
    func_8005C8A0_5D4A0(0);
    process = omAddPrcObj(func_8005C980_5D580, 0x1005U, 0, 0);
    process->user_data = boardPlayer4;
    do {
        _CheckFlag(0xD);
        if (sp3C != 0x51B) {
            sp3C = 0x51B;
            func_8005B518_5C118(D_800E1CF0_E28F0->amount, sp3C);
        }
        HuPrcVSleep();
        var_a0_2 = -1;
        if (D_800F6098_F6C98[arg0] & 0x800) {
            var_a0_2 = 0;
        }
        if (D_800F6098_F6C98[arg0] & 0x400) {
            var_a0_2 = 1;
        }
        if (D_800F6098_F6C98[arg0] & 0x200) {
            var_a0_2 = 2;
        }
        if (D_800F6098_F6C98[arg0] & 0x100) {
            var_a0_2 = 3;
        }
        if (var_a0_2 != -1) {
            sp1E += D_800CC7C4_CD3C4[(s16)sp1E << 2][var_a0_2];
            func_8005C8AC_5D4AC(boardPlayer4, sp1E);
            func_8007959C_7A19C(1);
            continue;
        }

        // wtf? if 0-ed to keep code in "correct" place
        if (0) {
            dummy:
            func_8007959C_7A19C(2);
            func_8005DEB0_5EAB0((s16)sp1E, var_s1);
            goto bail;
        }
        if (D_8010163C_10223C[arg0] & 0x8000) {
            func_8007959C_7A19C(2);
            tempBoardPlayer = BoardPlayerGet((s16)sp1E);
            func_8005C8A0_5D4A0(1);
            var_s1 = tempBoardPlayer->cpu_difficulty2;
            i = -1;
            if (func_8005DCA0_5E8A0(sp1E)) {
                i = 4;
            }
            while (1) {
                HuPrcVSleep();
                _CheckFlag(0xD);
                if (sp3C != 0x51C) {
                    sp3C = 0x51C;
                    func_8005B518_5C118(D_800E1CF0_E28F0->amount, sp3C);
                }
                if (D_800F6098_F6C98[arg0] & 0x200) {
                    if (i != 4 || var_s1 == 0) {
                        i = func_8005C78C_5D38C(tempBoardPlayer, -1);
                        if (i == 4) {
                            var_s1 = 2;
                        }
                    } else {
                        var_s1 -= 1;
                    }
                    func_8005DEB0_5EAB0((s16)sp1E, var_s1);
                    func_8007959C_7A19C(1);
                } else if (D_800F6098_F6C98[arg0] & 0x100) {
                    if (i != 4 || var_s1 == 2) {
                        i = func_8005C78C_5D38C(tempBoardPlayer, 1);
                        if (i == 4) {
                            var_s1 = 0;
                        } else {
                            var_s1 &= -1;
                        }
                    } else {
                        var_s1 += 1;
                    }
                    func_8005DEB0_5EAB0((s16)sp1E, var_s1);
                    func_8007959C_7A19C(1);
                }
                if (i >= 0) {
                    func_8005C6DC_5D2DC(tempBoardPlayer, i);
                    if (func_8005DCA0_5E8A0(sp1E) != 0) {
                        SprAnimSet(boardPlayer3->spriteGroup, sp1E, boardPlayer3->model[D_800CC7AC_CD3AC[gPlayers[(s16)sp1E].cpu_difficulty2 * 2]], 0);
                        SprAnimSet(boardPlayer3->spriteGroup, sp1E + 4, boardPlayer3->model[D_800CC7AC_CD3AC[(gPlayers[(s16)sp1E].cpu_difficulty2) * 2 + 1]], 0);
                        SprPosSet(boardPlayer3->spriteGroup, sp1E, D_800CC7B4_CD3B4[(s16)sp1E], D_800CC7BC_CD3BC[(s16)sp1E] + 8);
                        SprAttrReset(boardPlayer3->spriteGroup, sp1E + 4, 0x8000U);
                    } else {
                        SprAnimSet(boardPlayer3->spriteGroup, sp1E, boardPlayer3->model[D_800CC7A4_CD3A4[gPlayers[(s16)sp1E].port * 2]], 0);
                        SprPosSet(boardPlayer3->spriteGroup, sp1E, D_800CC7B4_CD3B4[(s16)sp1E], D_800CC7BC_CD3BC[(s16)sp1E] + 0x10);
                        SprAttrSet(boardPlayer3->spriteGroup, sp1E + 4, 0x8000U);
                    }
                }
                var_v0 = D_800F6098_F6C98[arg0];
                var_v0 &= 0x8000;
                if (var_v0) {
                    goto dummy;
                }

                var_v0 = D_800F6098_F6C98[arg0];
                var_v0 &= 0x4000;
                if (var_v0) {
                    func_8007959C_7A19C(4);
                    break;
                }
            }
            
            bail:
            func_8005C8A0_5D4A0(0);
            HuPrcVSleep();
        }
    } while (!(D_8010163C_10223C[arg0] & 0x4000));
    func_8007959C_7A19C(4);
    omDelPrcObj(process);
    func_8005E6E4_5F2E4(boardPlayer4);
    func_8005E6E4_5F2E4(boardPlayer3);
    func_8005E6E4_5F2E4(boardPlayer2);
    func_8005E6E4_5F2E4(boardPlayer1);
    return 4;
}

s16 func_8005D7D4_5E3D4(s16 type, s32 arg1) {
    switch (type) {
        case 1:
            return func_8005B264_5BE64(arg1);
        case 2:
            return func_8005CAD0_5D6D0(arg1);
        case 4:
            return func_8005B9A0_5C5A0(arg1);
        case 5:
            return func_8005C0D8_5CCD8(arg1);
        case 6:
            return func_8005C24C_5CE4C(arg1);
        case 7:
            return func_8005C3B0_5CFB0(arg1);
        case 8:
            return func_8005C508_5D108(arg1);
        default:
            return 0;
    }
}

void func_8005D88C_5E48C(void) {
    UnkBoard8* temp_s1;
    s16 var_s2;
    s16 temp_v0;
    s32 temp_s3;
    void* temp_v0_2;

    temp_s3 = (s32)HuPrcCurrentGet()->user_data;
    var_s2 = 1;
    temp_v0 = func_80061504_62104();
    
    if (temp_v0 != 0) {
        func_80061518_62118();
    }
    
    HuPrcVSleep();
    D_800FDC9C_FE89C = 1;
    temp_s1 = func_8005E688_5F288(1, 0);
    temp_v0_2 = DataRead(0xA00D6);
    temp_s1->model[0] = SprAnimRead(temp_v0_2);
    SprAnimSet(temp_s1->spriteGroup, 0, temp_s1->model[0], 0U);
    SprPrioSet(temp_s1->spriteGroup, 0, 9U);
    SprAttrSet(temp_s1->spriteGroup, 0, 0x1000);
    SprPosSet(temp_s1->spriteGroup, 0, 0xA0, 0x78);
    SprScaleSet(temp_s1->spriteGroup, 0, 40.0f, 30.0f);
    func_800824B4_830B4(temp_s1->spriteGroup, 0, 0, 0, 0, 0xC0);
    DataClose(temp_v0_2);
    
    do {
        HuPrcVSleep();
        var_s2 = func_8005D7D4_5E3D4(var_s2, temp_s3);
    } while (var_s2 != 0);
    
    if (D_800E1CF6_E28F6 == 0) {
        D_800FDC9C_FE89C = 0;
    }
    
    func_8005E6E4_5F2E4(temp_s1);
    
    if (temp_v0 != 0) {
        func_80061584_62184();
    }
    
    omDelPrcObj(NULL);
}

void func_8005DA20_5E620(s32 arg0) {
    Process *current;
    Process *process;
    s32 i;

    D_800F851A_F911A = 1;
    func_80078EC8_79AC8();
    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) != 0) {
            func_800884AC_890AC(i);
        }
    }
    func_800794F0_7A0F0(0x60);
    if (D_800F64B0_F70B0 != -1) {
        func_8001122C_11E2C(D_800F64B0_F70B0, 0x60);
    }
    func_80028334_28F34(D_800FD2A6_FDEA6, 2);
    func_80029EDC_2AADC(D_800FD2A6_FDEA6, 1);
    D_800E1CF0_E28F0 = 0;
    D_800E1CF4_E28F4 = 0;
    D_800E1CF6_E28F6 = 0;
    if (GwSystem.current_board_index == 5) {
        D_800E1CF8_E28F8 = 1;
    } else {
        D_800E1CF8_E28F8 = 0;
    }
    current = HuPrcCurrentGet();
    process = omAddPrcObj(func_8005D88C_5E48C, 0xEFFF, 0, 0);
    process->user_data = (void *)arg0;
    omPrcSetStatBit(process, 0x80);
    HuPrcChildLink(current, process);
    HuPrcChildWatch();
    func_80028334_28F34(D_800FD2A6_FDEA6, 6);
    func_800794F0_7A0F0(0x7F);
    if (D_800F64B0_F70B0 != -1) {
        func_8001122C_11E2C(D_800F64B0_F70B0, 0x7F);
    }
    if (D_800E1CF6_E28F6 != 0) {
        D_800CD41D_CE01D = 0;
        func_800794A8_7A0A8(0x5A);
        if (D_800F64B0_F70B0 != -1) {
            func_800114E8_120E8(D_800F64B0_F70B0, 0x5A);
            D_800F64B0_F70B0 = -1;
            func_80079464_7A064();
        }
        InitFadeOut(0, 0x10);
        HuPrcSleep(0x11);
        func_80063178_63D78();
        func_80062CC0_638C0();
        omOvlReturnEx(1);
        omOvlKill();
        HuPrcVSleep();
    }
    func_80078FF8_79BF8();
    D_800F851A_F911A = 0;
}

s16 GetCurrentPlayerIndex(void) {
    return GwSystem.current_player_index;
}

GW_PLAYER *BoardPlayerGet(s32 player) {
    if (player < 0) {
        player = GetCurrentPlayerIndex();
    }
    return &gPlayers[player];
}

s32 func_8005DC84_5E884(s16 player) {
    return player == GwSystem.current_player_index;
}

s32 func_8005DCA0_5E8A0(s16 player) {
    return BoardPlayerGet(player)->flags & 1;
}

void func_8005DCC8_5E8C8(s32 playerNo, s32 amount) {
    GW_PLAYER *player;

    player = BoardPlayerGet(playerNo);
    player->coins = player->coins + amount;
    if (player->coins > 999) {
        player->coins = 999;
    }
    if (player->coins < 0) {
        player->coins = 0;
    }
    if (player->coins_max <= player->coins) {
        player->coins_max = player->coins;
    }
}

s32 BoardSpaceGet(s32 arg0, s32 arg1) {
    return (BoardPlayerGet(arg0)->coins < arg1) ^ 1;
}

void func_8005DD68_5E968(s32 playerNo, s16 arg1, u16 arg2) {
    GW_PLAYER *player = BoardPlayerGet(playerNo);

    if (player == BoardPlayerGet(CUR_PLAYER)) {
        func_80044494_45094(player->player_obj, arg1, arg2);
        if ((player->turn_status != 0) & (arg1 < 7)) {
            func_800508E4_514E4(arg1, arg2);
        }
    }
}

void func_8005DDEC_5E9EC(s32 playerNo, s16 arg1, s16 arg2, s16 arg3, u16 arg4) {
    GW_PLAYER *player = BoardPlayerGet(playerNo);

    if (player == BoardPlayerGet(CUR_PLAYER)) {
        func_80044530_45130(player->player_obj, arg1, arg2, arg3, arg4);
        if ((player->turn_status != 0) & (arg1 < 7)) {
            func_80050910_51510(arg1, arg2, arg3, arg4);
        }
    }
}

void func_8005DEB0_5EAB0(s32 playerNo, u8 difficulty) {
    GW_PLAYER *player = BoardPlayerGet(playerNo);

    player->cpu_difficulty2 = difficulty;
    if (_CheckFlag(0xD) == 0) {
        player->cpu_difficulty = D_800CC7F0_CD3F0[difficulty];
    } else {
        player->cpu_difficulty = D_800CC7F4_CD3F4[difficulty];
    }
}

void func_8005DF18_5EB18(s32 playerNo) {
    GW_PLAYER *player = BoardPlayerGet(playerNo);

    if (_CheckFlag(0xD) == 0) {
        player->cpu_difficulty = D_800CC7F0_CD3F0[player->cpu_difficulty2];
    } else {
        player->cpu_difficulty = D_800CC7F4_CD3F4[player->cpu_difficulty2];
    }
}

void func_8005DF78_5EB78(void) {
    GW_PLAYER *player = HuPrcCurrentGet()->user_data;

    while (1) {
        HuPrcVSleep();
        if (player->flags & PLAYER_UNK_04) {
            continue;
        }
        func_800B3160_B3D60(&player->player_obj->scale, 1.0f, 1.0f, 1.0f);
    }
}

void func_8005DFE8_5EBE8(s16 playerNo, u32 *motions, s32 type) {
    GW_PLAYER *player = BoardPlayerGet(playerNo);
    u8 chr;

    player->turn = playerNo;
    chr = player->character;
    if (chr < 6) {
        switch (type) {
            case 0:
                player->player_obj = func_80043510_44110(D_800CC8D0_CD4D0[GwSystem.current_board_index][chr], motions);
                break;
            case 1:
                player->player_obj = func_80043510_44110(D_800CC908_CD508[GwSystem.current_board_index][chr], motions);
                break;
            case 2:
                player->player_obj = func_80043510_44110(D_800CC940_CD540[GwSystem.current_board_index][chr], motions);
                break;
        }
    } else {
        player->player_obj = func_80043510_44110(chr, motions);
    }
    player->unk_20 = omAddPrcObj(func_8005DF78_5EB78, 0x5000, 0, 0);
    ((Process *)player->unk_20)->user_data = player;
}

void func_8005E130_5ED30(s16 arg0, s32 arg1) {
    func_8005DFE8_5EBE8((s32)arg0, arg1, 0);
}

void func_8005E154_5ED54(s16 playerNo) {
    GW_PLAYER *player = BoardPlayerGet(playerNo);

    func_8005DFE8_5EBE8(playerNo, D_800CC8B8_CD4B8[player->character], 0);
}

void func_8005E1A0_5EDA0(s16 arg0) {
    BoardPlayerGet((s32)arg0);
    func_8005DFE8_5EBE8(arg0, 0, 0);
}

s32 func_8005E1DC_5EDDC(s16 player) {
    return D_800CC940_CD540[GwSystem.current_board_index][BoardPlayerGet(player)->character];
}

void func_8005E228_5EE28(s16 player, u8 arg1) {
    func_80043DF4_449F4(BoardPlayerGet(player)->player_obj, arg1);
}

void func_8005E260_5EE60(s16 playerIndex) {
    GW_PLAYER* temp_v0;

    temp_v0 = BoardPlayerGet(playerIndex);
    if (temp_v0->player_obj != 0) {
        if (temp_v0->unk_20 != 0) {
            omDelPrcObj(temp_v0->unk_20);
        }
        func_8004430C_44F0C(temp_v0->player_obj);
        temp_v0->player_obj = 0;
    }
}

void func_8005E2B8_5EEB8(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        BoardPlayerGet(i)->player_obj = NULL;
    }
}

void func_8005E2F4_5EEF4(void) {
}

void func_8005E2FC_5EEFC(void) {
}
