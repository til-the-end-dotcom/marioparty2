#include "common.h"
#include "game/board.h"
#include "enums.h"

void func_8004CBDC_4D7DC(Unk3 *arg0);
void func_8004CA60_4D660(Unk3 *arg0);
void func_8008D530_8E130(s16, u8, u8, u8);
void func_8004CF94_4DB94(void);
void func_8004DF3C_4EB3C(void);
void func_8004E1A8_4EDA8(void);

extern u8 D_80102720_103320;
extern Unk3 *D_800CC03C_CCC3C;
extern Unk3 *D_800CC040_CCC40;
extern Unk3 *D_800CC044_CCC44;
extern s32 D_800CC04C_CCC4C[10];
extern s16 D_800CC074_CCC74[10];
extern s16 D_800DF710_E0310;
extern s16 D_800DF712_E0312;

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004CA60_4D660);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004CBDC_4D7DC);

void func_8004CC14_4D814(omObjData *arg0) {
    Unk3 *temp_a0;

    temp_a0 = (Unk3 *)arg0->data;
    if ((temp_a0->unk_01 == 1) && (D_80102720_103320 != 0)) {
        if (temp_a0->winID >= 0) {
            func_8004CBDC_4D7DC(temp_a0);
        }
    } else if (temp_a0->winID < 0) {
        func_8004CA60_4D660(temp_a0);
    }
}

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004CC7C_4D87C);

void func_8004CD70_4D970(Unk3 *arg0) {
    if (arg0 != NULL) {
        arg0->unk_04->data = NULL;
        omDelObj(arg0->unk_04);
        if (arg0->winID >= 0) {
            func_8008CCA8_8D8A8(arg0->winID);
            HuMemMemoryFreeTemp(arg0->unk_0C);
            if (arg0->unk_10 != NULL) {
                HuMemMemoryFreeTemp(arg0->unk_10);
            }
        }
        HuMemMemoryFreeTemp(arg0);
    }
}

void func_8004CDE0_4D9E0(void) {
    D_800DF710_E0310 = -1;
    D_800DF712_E0312 = -1;
}

s16 func_8004CDF8_4D9F8(s32 arg0, s32 arg1) {
    return ((arg1 ^ arg0) << 0x10) != 0;
}

void func_8004CE08_4DA08(s16 arg0, s16 arg1) {
    if (arg1 == GetCurrentPlayerIndex()) {
        D_800DF710_E0310 = arg1;
        D_800DF712_E0312 = arg0;
        return;
    }
    D_800DF710_E0310 = arg0;
    D_800DF712_E0312 = arg1;
}

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004CE80_4DA80);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004CF94_4DB94);

void func_8004D5B0_4E1B0(void) {
    Process *proc;

    proc = HuPrcCurrentGet();
    HuPrcChildLink(proc, omAddPrcObj(func_8004CF94_4DB94, 0x1003, 0, 0));
    HuPrcChildWatch();
}

s16 func_8004D600_4E200(void) {
    return D_800DF710_E0310;
}

void func_8004D60C_4E20C(s32 idx, void (*func)()) {
    D_800DF718_E0318[idx] = func;
}

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D620_4E220);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D6A0_4E2A0);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D734_4E334);

s32 func_8004D758_4E358(void) {
    D_800DF718_E0318[3]();
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D780_4E380);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D7A0_4E3A0);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D858_4E458);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D8B0_4E4B0);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D944_4E544);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004DA2C_4E62C);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004DAC4_4E6C4);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004DB1C_4E71C);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004DBA8_4E7A8);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004DC0C_4E80C);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004DE7C_4EA7C);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004DF3C_4EB3C);

void func_8004E10C_4ED0C(s32 playerNo) {
    Process* temp_s1;
    Process* temp_v0;

    D_800F851A_F911A = 1;
    func_80078EC8_79AC8();
    temp_s1 = HuPrcCurrentGet();
    temp_v0 = omAddPrcObj(func_8004DF3C_4EB3C, 0x1005, 0, 0);
    temp_v0->user_data = (void*)playerNo;
    omPrcSetStatBit(temp_v0, 0x80);
    HuPrcChildLink(temp_s1, temp_v0);
    HuPrcChildWatch();
    func_80078FF8_79BF8();
    D_800F851A_F911A = 0;
}

void func_8004E1A8_4EDA8(void) {
    s16 sp18[2];
    s16 win;
    s32 playerNo;
    s8 itemID;
    s32 savedItemID;
    s32 padNo;

    playerNo = (s32)(HuPrcCurrentGet()->user_data);
    padNo = gPlayers[playerNo].port;
    savedItemID = 0;

    itemID = gPlayers[playerNo].item;
    if (itemID != -1) {
        savedItemID = itemID;
    }

    func_8008DBE0_8E7E0(sp18, 506, 516);
    win = func_8008E73C_8F33C(D_800CC074_CCC74[savedItemID], 0xA0 - (sp18[0] / 2), 0x3C, sp18[0], sp18[1], 0);
    func_8008D530_8E130(win, 0, 0x78, 0);
    func_800890CC_89CCC(win, D_800CC04C_CCC4C[savedItemID], -1, -1);
    func_8008E978_8F578(win);
    D_800CC03C_CCC3C = func_8004CC7C_4D87C(0x10, 0xA0, 0);
    D_800CC040_CCC40 = func_8004CC7C_4D87C(0x11, 0xAE, 0);
    D_800CC044_CCC44 = func_8004CC7C_4D87C(4, 0xBC, 0);

    while (1) {
        if ((D_800F6098_F6C98[padNo] & B_BUTTON)) {
            break;
        }
        if (D_800FC9E0_FD5E0[padNo] & R_CBUTTONS) {
            savedItemID++;
            savedItemID %= 10;
            func_8008AD44_8B944(win);
            func_800890CC_89CCC(win, D_800CC04C_CCC4C[savedItemID], -1, -1);
            func_8008EBE4_8F7E4(win, D_800CC074_CCC74[savedItemID]);
        }
        if (D_800FC9E0_FD5E0[padNo] & L_CBUTTONS) {
            savedItemID -= 1;
            if (savedItemID < 0) {
                savedItemID = 9;
            }
            func_8008AD44_8B944(win);
            func_800890CC_89CCC(win, D_800CC04C_CCC4C[savedItemID], -1, -1);
            func_8008EBE4_8F7E4(win, D_800CC074_CCC74[savedItemID]);
        }
        HuPrcVSleep();
    }

    func_8004CD70_4D970(D_800CC03C_CCC3C);
    func_8004CD70_4D970(D_800CC040_CCC40);
    func_8004CD70_4D970(D_800CC044_CCC44);
    func_8008EED8_8FAD8(win, 0);
    func_8008CCA8_8D8A8(win);
    omDelPrcObj(NULL);
}

void func_8004E484_4F084(s32 arg0) {
    Process* temp_s2;
    Process* temp_v0;

    temp_s2 = HuPrcCurrentGet();
    temp_v0 = omAddPrcObj(func_8004E1A8_4EDA8, 0x1005, 0, 0);
    temp_v0->user_data = (void*)arg0;
    omPrcSetStatBit(temp_v0, 0x80);
    HuPrcChildLink(temp_s2, temp_v0);
    HuPrcChildWatch();
}

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004E4FC_4F0FC);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004E89C_4F49C);

void func_8004E904_4F504(void) {
    D_800DF718_E0318[8]();
}

void func_8004E928_4F528(void) {
    D_800DF718_E0318[9]();
}

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004E94C_4F54C);

void func_8004E9A8_4F5A8(void) {
    D_800DF718_E0318[10]();
}

void func_8004E9CC_4F5CC(void) {
    D_800DF718_E0318[12]();
}

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004E9F0_4F5F0);

void func_8004EA28_4F628(void) {
    D_800DF718_E0318[13]();
}
