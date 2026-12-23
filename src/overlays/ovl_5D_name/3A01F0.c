#include "common.h"
#include "game/malloc.h"
#include "game/board.h"

typedef struct SharksPathPoint {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 dist;
} SharksPathPoint;

typedef struct ItemMessages {
    /* 0x00 */ s32 none;
    /* 0x04 */ s32 changed;
    /* 0x08 */ s32 unchanged;
    /* 0x0C */ s32 unk_0C[3];
} ItemMessages;

extern s16 D_8010CC8C_3AA67C_name_5D;
extern s16 D_8010CC8E_3AA67E_name_5D;
extern s16 D_8010CC90_3AA680_name_5D;
extern s16 D_8010CC92_3AA682_name_5D;
extern s16 D_8010CC4C_3AA63C_name_5D;
extern u16 D_8010CDE4_3AA7D4_name_5D;
extern s16 D_8010CE2A_3AA81A_name_5D;
// "CRot   (%f,%f,%f)\n"
// "Center (%f,%f,%f)\n"
extern s16 D_8010CE28_3AA818_name_5D;
extern s16 D_8010CDF4_3AA7E4_name_5D;
extern s16 D_8010CDB8_3AA7A8_name_5D;
extern s16 D_8010CC4E_3AA63E_name_5D;
extern s16 D_8010CCE4_3AA6D4_name_5D;
extern s16 D_8010CCD0_3AA6C0_name_5D;
extern u16 D_8010163C_10223C[];
extern u16 D_800F9D24_FA924[];
extern u16 D_8010CC5C_3AA64C_name_5D[];
extern u16 D_8010CC70_3AA660_name_5D[];
extern u16 D_8010CC80_3AA670_name_5D[];
extern s16 D_8010C562_3A9F52_name_5D;
extern s16 D_8010C030_3A9A20_name_5D[];
extern s16 D_8010C018_3A9A08_name_5D[];
extern ItemMessages D_8010B300_3A8CF0_name_5D[];
extern s32 D_800F8CD0_F98D0;
extern s16 D_800F9208_F9E08;
extern u16 D_800FD80C_FE40C;
extern u16 D_800CAD94[][4];

void func_8002BED4_2CAD4(s16 arg0, f32 du, f32 dv, u16 w, u16 h, s32 name, u8 reset);
void func_8001A6BC_1B2BC(u16, s16);
void func_80107FE4_3A59D4_name_5D(omObjData *);
void func_80104224_3A1C14_name_5D(void *ptr);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80102800_3A01F0_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_801029EC_3A03DC_name_5D);

void func_8010336C_3A0D5C_name_5D(s16 item) {
    s8 text[8];

    if (D_8010C030_3A9A20_name_5D[item] == 0) {
        func_800890CC_89CCC(D_8010C562_3A9F52_name_5D, D_8010B300_3A8CF0_name_5D[item].none, -1, -1);
    } else {
        sprintf((char *)text, "%2d", D_8010C030_3A9A20_name_5D[item]);
        if (text[0] == '0') {
            text[0] = 0x10;
        }
        func_80089308_89F08(D_8010C562_3A9F52_name_5D, (u32)text, 0);
        if (D_8010C030_3A9A20_name_5D[item] != D_8010C018_3A9A08_name_5D[item]) {
            func_800890CC_89CCC(D_8010C562_3A9F52_name_5D, D_8010B300_3A8CF0_name_5D[item].changed, -1, -1);
        } else {
            func_800890CC_89CCC(D_8010C562_3A9F52_name_5D, D_8010B300_3A8CF0_name_5D[item].unchanged, -1, -1);
        }
    }
    while (func_8008BA30_8C630(D_8010C562_3A9F52_name_5D) != 0) {
        HuPrcVSleep();
    }
}

void func_801034C0_3A0EB0_name_5D(void) {
    f32 offset;

    offset = 0.0f;
    while (TRUE) {
        func_8002BED4_2CAD4(D_8010CCD0_3AA6C0_name_5D, 0.0f, -offset, 32, 32, (s32)"extru1", 0);
        offset += 0.3f;
        if (offset > 32.0f) {
            offset = 0.0f;
        }
        HuPrcVSleep();
    }
}

void func_80103580_3A0F70_name_5D(void *ptr) {
    func_80104224_3A1C14_name_5D(ptr);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_8010359C_3A0F8C_name_5D);

void func_80103E58_3A1848_name_5D(s16 type) {
    s16 groups[4];
    s16 a;
    s16 b;
    s16 temp;
    s16 i;

    D_800F9208_F9E08 = 0;
    if (type == 1 || type == 2) {
        return;
    }
    if (type == 0 || type == 3) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            gPlayers[i].group = 0;
        }
        return;
    }
    if (type == 4) {
        GwSystem.current_player_index = 0;
        gPlayers[0].group = 0;
        gPlayers[1].group = gPlayers[2].group = gPlayers[3].group = 1;
        return;
    }
    for (i = 0; i < 20; i++) {
        a = rand8() % 4;
        b = rand8() % 4;
        temp = groups[a]; /* groups is never set in the original */
        groups[a] = groups[b];
        groups[b] = temp;
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        gPlayers[i].group = groups[i];
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80103FF0_3A19E0_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80104224_3A1C14_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_801045F0_3A1FE0_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_801049A8_3A2398_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_8010543C_3A2E2C_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80105648_3A3038_name_5D);

void func_8010608C_3A3A7C_name_5D(void) {
    f32 alpha;
    s16 time;
    s16 i;

    for (time = 0; time < 6; time++) {
        alpha = (5 - time) / 5.0f * 256.0f;
        for (i = 0; i < 6; i++) {
            func_8001A6BC_1B2BC(D_8010CC5C_3AA64C_name_5D[i], alpha);
        }
        for (i = 0; i < 4; i++) {
            func_8001A6BC_1B2BC(D_8010CC70_3AA660_name_5D[i], alpha);
            func_8001A6BC_1B2BC(D_8010CC80_3AA670_name_5D[i], alpha);
        }
        HuPrcVSleep();
    }
}

void func_80106208_3A3BF8_name_5D(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    D_8010CC8C_3AA67C_name_5D = arg0;
    D_8010CC8E_3AA67E_name_5D = arg2;
    D_8010CC90_3AA680_name_5D = arg1;
    D_8010CC92_3AA682_name_5D = arg3;
    D_8010CC4C_3AA63C_name_5D = 1;
}

void func_80106238_3A3C28_name_5D(void) {
    s8 cur = 0;
    s16 active = 0;
    u16 spr1;
    u16 spr2;
    s16 alpha;
    s16 prev;
    s16 delta;
    s16 id1;
    s16 id2;

    D_8010CC4E_3AA63E_name_5D = 0;
    D_8010CC4C_3AA63C_name_5D = 0;
    id1 = func_8001A2F8_1AEF8(0x900C7);
    id2 = func_8001A2F8_1AEF8(0x900C8);
    spr1 = func_8001AAAC_1B6AC(id1, 0, 1);
    spr2 = func_8001AAAC_1B6AC(id2, 0, 1);
    func_8001A788_1B388(spr1, 0x4800);
    func_8001A788_1B388(spr2, 0x4800);
    espPosSet(spr1, 160, 120);
    espPosSet(spr2, 160, 120);
    espDispOff(spr1);
    espDispOff(spr2);
    alpha = 0;
    delta = 0;
    while (1) {
        HuPrcVSleep();
        if (cur != D_8010CC4E_3AA63E_name_5D) {
            cur = D_8010CC4E_3AA63E_name_5D;
            active = 1;
            delta = (D_8010CC4E_3AA63E_name_5D != 0) ? 63 : -63;
        }
        if (active) {
            prev = alpha;
            alpha += delta;
            if (alpha >= 255) {
                active = 0;
                alpha = 255;
            } else if (alpha <= 0) {
                active = 0;
                alpha = 0;
            }
            if (alpha != 0) {
                if (prev == 0) {
                    espDispOn(spr1);
                    espDispOn(spr2);
                }
                func_8001A6BC_1B2BC(spr1, alpha);
                func_8001A6BC_1B2BC(spr2, alpha);
            } else {
                espDispOff(spr1);
                espDispOff(spr2);
            }
        }
        if (D_8010CC4C_3AA63C_name_5D != 0) {
            espPosSet(spr1, D_8010CC8C_3AA67C_name_5D, D_8010CC90_3AA680_name_5D);
            espPosSet(spr2, D_8010CC8E_3AA67E_name_5D, D_8010CC92_3AA682_name_5D);
            D_8010CC4C_3AA63C_name_5D = 0;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80106468_3A3E58_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80106CC4_3A46B4_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80106F5C_3A494C_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_801075D0_3A4FC0_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_801077B8_3A51A8_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80107B20_3A5510_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80107B8C_3A557C_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80107BE0_3A55D0_name_5D);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", func_80107C20_3A5610_name_5D);

void func_80107F70_3A5960_name_5D(omObjData *obj) {
    if (D_8010CDE4_3AA7D4_name_5D != 0 || D_801011FC_101DFC != 0) {
        if (D_8010CE2A_3AA81A_name_5D == 0) {
            InitFadeOut(0, 8);
            func_800794A8_7A0A8(30);
            func_80079614_7A214(30);
        }
        obj->func = func_80107FE4_3A59D4_name_5D;
    }
}

void func_80107FE4_3A59D4_name_5D(omObjData *obj) {
    s32 stat;

    if (func_8008F618_90218() == 0) {
        func_8001AC44_1B844(D_8010CCE4_3AA6D4_name_5D);
        func_8008CE5C_8DA5C();
        stat = 0x100;
        if (D_8010CE28_3AA818_name_5D == 0x58) {
            stat = 0x1000;
        }
        switch (D_8010CDF4_3AA7E4_name_5D) {
            case 0:
                omOvlReturnEx(1);
                break;
            case 2:
                omOvlCallEx(D_8010CE28_3AA818_name_5D, D_8010CDB8_3AA7A8_name_5D, stat | 0x11);
                break;
            case 1:
                omOvlGotoEx(D_8010CE28_3AA818_name_5D, D_8010CDB8_3AA7A8_name_5D, stat | 0x11);
                break;
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B62C_3A901C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B63C_3A902C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B64C_3A903C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B65C_3A904C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B66C_3A905C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B67C_3A906C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B68C_3A907C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B69C_3A908C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B6AC_3A909C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B6BC_3A90AC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B6CC_3A90BC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B6DC_3A90CC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B6EC_3A90DC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B6FC_3A90EC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B70C_3A90FC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B71C_3A910C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B72C_3A911C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B73C_3A912C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B74C_3A913C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B75C_3A914C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B76C_3A915C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B77C_3A916C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B78C_3A917C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B79C_3A918C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B7AC_3A919C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B7BC_3A91AC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B7CC_3A91BC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B7DC_3A91CC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B7EC_3A91DC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B7FC_3A91EC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B80C_3A91FC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B81C_3A920C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B82C_3A921C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B83C_3A922C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B84C_3A923C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B85C_3A924C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B86C_3A925C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B87C_3A926C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B88C_3A927C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B89C_3A928C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B8AC_3A929C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B8BC_3A92AC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B8CC_3A92BC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B8DC_3A92CC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B8EC_3A92DC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B8FC_3A92EC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B90C_3A92FC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B91C_3A930C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B92C_3A931C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B93C_3A932C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B94C_3A933C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B95C_3A934C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B96C_3A935C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B97C_3A936C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B98C_3A937C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B99C_3A938C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B9AC_3A939C_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B9BC_3A93AC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B9CC_3A93BC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B9DC_3A93CC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B9EC_3A93DC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010B9FC_3A93EC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010BA0C_3A93FC_name_5D);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_5D_name/3A01F0", D_8010BA1C_3A940C_name_5D);
