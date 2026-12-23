#include "common.h"

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s8 unk04;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u8 unk06;
    /* 0x07 */ u8 unk07;
} D_800B2350_main_Struct;

omObjData *func_80073328_73F28(u32, s16, s16, s16);
s16 func_80073014_73C14(u32 arg0, D_800B2350_main_Struct *arg1);
void func_80073124_73D24(omObjData *);
s16 func_800797DC_7A3DC(s16 arg0, s16 player);
void func_800798F8_7A4F8(s32 seNo, s32 pitch);
void func_800795D8_7A1D8(s16, s8);
s32 func_80075390_75F90(s32);

extern D_800B2350_main_Struct D_800E2070_E2C70[];
extern omObjData *D_800E20A0_E2CA0;
extern u8 D_800CD180_CDD80[];
extern s16 D_800E20B0_E2CB0;
extern u8 D_800CD214_CDE14[];
extern u8 D_800CD190_CDD90[];
extern u16 D_800CD194_CDD94[];
extern u8 *D_800CD1FC_CDDFC[];

#include "game/board.h"
#include "game/window.h"

typedef struct VoiceClip {
    /* 0x00 */ s8 unk00;
    /* 0x01 */ s8 unk01;
    /* 0x02 */ s8 unk02;
} VoiceClip; // Size 0x3

extern VoiceClip D_800CD220_CDE20[];
extern s16 D_800FD2A2_FDEA2;
extern s16 D_800FD840_FE440;
void func_80067E6C_68A6C(s32);
void func_8008D904_8E504(s16, u32, s8);

s32 func_80072FA0_73BA0(s32 arg0) {
    u32 var_v0;
    u32 var_v1;

    for (var_v1 = 0; var_v1 < 13; var_v1++) {
        if ((arg0 & 0xFF) == D_800CD180_CDD80[var_v1]) {
            break;
        }
    }
    if (var_v1 >= 13) {
        var_v1 = -1;
    }
    return var_v1;
}

void func_80072FDC_73BDC(void) {
    s32 var_v1;

    D_800E20A0_E2CA0 = NULL;
    for (var_v1 = 0; var_v1 < 6; var_v1++) {
        D_800E2070_E2C70[var_v1].unk00 = -1;
    }
}

s16 func_80073014_73C14(u32 arg0, D_800B2350_main_Struct *arg1) {
    s32 index;
    s32 chr;
    s32 i;
    s16 base;
    s16 ofs;

    index = func_80072FA0_73BA0(arg0);
    if (index < 0) {
        return -1;
    }
    chr = (arg0 >> 16) & 0xFF;
    for (i = 0; i < 6; i++) {
        if (chr == D_800CD214_CDE14[i]) {
            break;
        }
    }
    if (i >= 6) {
        return -1;
    }
    chr = i;
    for (i = 1; i < 3; i++) {
        if (index < D_800CD190_CDD90[i]) {
            break;
        }
    }
    i--;
    base = D_800CD194_CDD94[i];
    ofs = D_800CD1FC_CDDFC[chr][index];
    i = ofs;
    if (i == 0xFF) {
        ofs = -1;
        base = -1;
    }
    if (arg1 != NULL) {
        arg1->unk00 = base;
        arg1->unk06 = chr;
        i = (ofs + 1) >> 1;
        arg1->unk07 = i;
    }
    return ofs;
}

void func_80073124_73D24(omObjData *obj) {
    s32 i;
    s16 id;
    u8 type;
    s32 sfx;

    for (i = 0; i < 6; i++) {
        if (D_800E2070_E2C70[i].unk00 < 0) {
            continue;
        }
        if (D_800E2070_E2C70[i].unk07 != 0) {
            D_800E2070_E2C70[i].unk07--;
            continue;
        }
        type = D_800E2070_E2C70[i].unk05;
        if (type < 4) {
            id = func_800797DC_7A3DC(D_800E2070_E2C70[i].unk00 + 1, (s8)type);
        } else {
            sfx = D_800E2070_E2C70[i].unk00 + D_800E2070_E2C70[i].unk06 + 1;
            id = func_8007975C_7A35C(sfx, obj->work[0]);
            obj->work[0]++;
            if (obj->work[0] >= 4) {
                obj->work[0] = 0;
            }
        }
        if (id >= 0) {
            if (D_800E2070_E2C70[i].unk02 >= 0) {
                func_800798F8_7A4F8(id, D_800E2070_E2C70[i].unk02);
            }
            if (D_800E2070_E2C70[i].unk04 >= 0) {
                func_800795D8_7A1D8(id, D_800E2070_E2C70[i].unk04);
            }
        }
        D_800E2070_E2C70[i].unk00 = -1;
    }
}

omObjData *func_800732B0_73EB0(u32 arg0) {
    return func_80073328_73F28(arg0, -1, -1, -1);
}

omObjData *func_800732D4_73ED4(u32 arg0, s16 arg1) {
    return func_80073328_73F28(arg0, arg1, -1, -1);
}

omObjData *func_800732FC_73EFC(u32 arg0, s16 arg1, s16 arg2) {
    return func_80073328_73F28(arg0, arg1, -1, arg2);
}

omObjData *func_80073328_73F28(u32 arg0, s16 arg1, s16 arg2, s16 arg3) {
    D_800B2350_main_Struct sp18;
    omObjData *temp_v0_2;

    if (func_80073014_73C14(arg0, &sp18) >= 0) {
        u8 temp_06 = sp18.unk06;

        D_800E2070_E2C70[temp_06].unk00 = sp18.unk00;
        D_800E2070_E2C70[temp_06].unk02 = arg1;
        D_800E2070_E2C70[temp_06].unk04 = arg2;
        D_800E2070_E2C70[temp_06].unk05 = arg3;
        D_800E2070_E2C70[temp_06].unk06 = sp18.unk06;
        D_800E2070_E2C70[temp_06].unk07 = sp18.unk07;
        if (D_800E20A0_E2CA0 == NULL) {
            D_800E20A0_E2CA0 = omAddObj(32000, 0, 0, -1, func_80073124_73D24);
            D_800E20A0_E2CA0->work[0] = 0;
        }
    }
    return D_800E20A0_E2CA0;
}

void func_80073410_74010(s16 arg0) {
    D_800E20B0_E2CB0 = arg0;
    if (arg0 >= 0) {
        func_80067E6C_68A6C(D_800CD220_CDE20[arg0].unk00);
        D_800FD2A2_FDEA2 = D_800CD220_CDE20[arg0].unk01;
        D_800FD840_FE440 = D_800CD220_CDE20[arg0].unk02;
    } else {
        func_80067E6C_68A6C(arg0);
        D_800FD840_FE440 = D_800FD2A2_FDEA2 = -1;
    }
}

s32 func_800734B0_740B0(s16 arg0) {
    if (arg0 >= 0) {
        return D_800CD220_CDE20[arg0].unk00;
    }
    return -1;
}

void func_800734E8_740E8(void) {
    s16 index = D_800E20B0_E2CB0;

    if (_CheckFlag(0x16) != 0 && index >= 0) {
        _ClearFlag(0x16);
        func_800753D4_75FD4(index + 9);
    }
}

s32 func_80073538_74138(void) {
    if (D_800E20B0_E2CB0 >= 0) {
        return func_80075390_75F90(D_800E20B0_E2CB0 + 9);
    }
    return 1;
}

s16 func_8007356C_7416C(s32 mess) {
    u8 port = gPlayers[0].port;
    s16 win;
    s16 choice;

    func_8007959C_7A19C(0);
    win = func_800888A8_894A8(0x5F, 0x32, 0x81, 0x22, 0, 0);
    func_80089A7C_8A67C(win, 5);
    func_80089B2C_8A72C(win, 0xDC);
    if (mess != 0) {
        func_800890CC_89CCC(win, mess, -1, -1);
    }
    func_80089A48_8A648(win, 0);
    while (func_8008BA30_8C630(win) != 0) {
        HuPrcVSleep();
    }
    func_8008D59C_8E19C(win, 1 << port);
    choice = func_8008BB48_8C748(win, 0, 0);
    func_8008CCA8_8D8A8(win);
    func_8007959C_7A19C(0);
    return choice;
}

s16 func_80073688_74288(s32 mess) {
    s16 index = D_800E20B0_E2CB0;
    s16 win;

    func_8007959C_7A19C(0);
    win = func_800888A8_894A8(0x48, 0x96, 0xAD, 0x30, 0, 0);
    func_80089A7C_8A67C(win, 5);
    func_80089B2C_8A72C(win, 0xDC);
    func_8008D88C_8E48C(win);
    if (mess == 0) {
        if (index != -2) {
            func_8008D904_8E504(win, D_800CD220_CDE20[index].unk00 + 0x3D9, 0);
        }
    } else {
        func_800890CC_89CCC(win, mess, -1, -1);
    }
    func_80089A48_8A648(win, 0);
    func_8007959C_7A19C(0);
    return win;
}

void func_80073790_74390(void) {
    Vec pos;
    GW_PLAYER *player = BoardPlayerGet(-1);

    func_8005DD68_5E968(-1, -1, 2);
    func_8005670C_5730C(&pos);
    func_80056B78_57778(&player->player_obj->rot, &pos, &player->player_obj->rot, 8);
}
