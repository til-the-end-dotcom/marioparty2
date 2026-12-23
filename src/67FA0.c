#include "common.h"
#include "game/board.h"
#include "game/sprite.h"

void func_8005E6E4_5F2E4(UnkBoard8 *arg0);
void func_800674BC_680BC(UnkBoard8 *arg0);
UnkBoard8 *func_800673A0_67FA0(void);
void func_80067558_68158(void);
f32 func_80052E5C_53A5C(void);
void func_800537A0_543A0(Vec2f *arg0);
void func_800E6FCC_shared_board(void);
void func_80067C18_68818(void);
void func_8006784C_6844C(void);
void func_80053F54_54B54(void);
s16 func_80062CCC_638CC(void);
s32 func_80046D2C_4792C(s32 arg0);
void func_80046E94_47A94(s32 arg0);
u16 func_800536E4_542E4(Vec2f* arg0);
void func_80061518_62118(void);
void func_80061584_62184(void);
void func_800517C0_523C0(void);
void func_80051788_52388(void);
void func_800514F0_520F0(void);
void func_80052E68_53A68(f32 zoom);
void func_80046EFC_47AFC(s32 arg0);
void func_80067820_68420(void);

extern Object* D_800E2020_E2C20[];
extern f32 D_800E2030_E2C30;
extern Vec2f D_800E2034_E2C34;
extern s32 D_80100028_100C28;

INCLUDE_ASM("asm/nonmatchings/67FA0", func_800673A0_67FA0);

void func_800674BC_680BC(UnkBoard8 *arg0) {
    func_8005E6E4_5F2E4(arg0);
}

void func_800674D8_680D8(UnkBoard8* arg0, u16 arg1) {
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if ((arg1 >> i) & 1) {
            SprAttrSet(arg0->spriteGroup, i, 0x8000);
        } else {
            SprAttrReset(arg0->spriteGroup, i, 0x8000);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/67FA0", func_80067558_68158);

void func_80067720_68320(void) {
    GW_PLAYER* player;
    Object* temp_a0;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        player = BoardPlayerGet(i);
        temp_a0 = player->player_obj;
        player->player_obj = D_800E2020_E2C20[i];
        D_800E2020_E2C20[i] = temp_a0;
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        player = BoardPlayerGet(i);
        if (gPlayers[i].turn_status == 0) {
            func_80044258_44E58(player->player_obj);
        }
        func_8004430C_44F0C(D_800E2020_E2C20[i]);
    }
    
    if (D_800CC1F0_CCDF0 != NULL) {
        func_80044258_44E58(D_800CC1F0_CCDF0);
    }
}

void func_80067804_68404(void) {
    func_80067558_68158();
}

INCLUDE_ASM("asm/nonmatchings/67FA0", func_80067820_68420);

void func_8006784C_6844C(void) {
    Vec2f pos;
    f32 camSpeed;
    f32 zoom;
    s16 step;
    s16 moveTimer;
    s32 pad;
    UnkBoard8 *icons;
    Unk3 *help2;
    Unk3 *help1;
    s32 hidden;

    help2 = NULL;
    pad = (s32)HuPrcCurrentGet()->user_data;
    hidden = 0;
    moveTimer = 0;
    camSpeed = func_8005398C_5458C();
    if (func_80062CCC_638CC() == 0) {
        InitFadeOut(6, 8);
        HuPrcSleep(8);
        hidden = func_80046D2C_4792C(GwSystem.current_player_index);
        func_80046E94_47A94(GwSystem.current_player_index);
        func_800794F0_7A0F0(0x60);
    }
    func_80067804_68404();
    InitFadeIn(6, 8);
    HuPrcSleep(7);
    icons = func_800673A0_67FA0();
    help1 = func_8004CC7C_4D87C(4, 0xA0, 0);
    if (D_80100028_100C28 != NULL) {
        help2 = func_8004CC7C_4D87C(6, 0x3C, 0);
    }
    func_80053980_54580(3.5f);

    do {
        step = 16;
        HuPrcVSleep();
        func_800537A0_543A0(&pos);
        func_800674D8_680D8(icons, func_800536E4_542E4(&pos));

        if (D_80101504_102104[pad] & 0x200) {
            pos.x -= step;
            moveTimer = 15;
        }
        if (D_80101504_102104[pad] & 0x100) {
            pos.x += step;
            moveTimer = 15;
        }
        if (D_80101504_102104[pad] & 0x800) {
            pos.y -= step;
            moveTimer = 15;
        }
        if (D_80101504_102104[pad] & 0x400) {
            pos.y += step;
            moveTimer = 15;
        }
        func_800536E4_542E4(&pos);

        if (moveTimer != 0) {
            moveTimer--;
            func_80061518_62118();
        } else {
            func_80061584_62184();
        }

        if (gPlayers[GwSystem.current_player_index].flags & 1) {
            func_8008D23C_8DE3C();
            break;
        }
    } while (D_800FA198_FAD98 != 0 && !(D_800F6098_F6C98[pad] & 0xE010));

    func_8004CD70_4D970(help1);
    if (help2 != NULL) {
        func_8004CD70_4D970(help2);
    }
    func_800674BC_680BC(icons);
    InitFadeOut(6, 8);
    HuPrcSleep(8);
    if (func_80062CCC_638CC() == 0) {
        func_800517C0_523C0();
        func_80051788_52388();
        func_80053980_54580(-1.0f);
        zoom = func_80053614_54214();
        func_80053608_54208(1.0f);
        func_800514F0_520F0();
        func_80052E68_53A68(D_800E2030_E2C30);
        func_800536E4_542E4(&D_800E2034_E2C34);
        HuPrcVSleep();
        func_80053608_54208(zoom);
        if (hidden != 0) {
            func_8004655C_4715C(GwSystem.current_player_index);
        }
        func_80046EFC_47AFC(GwSystem.current_player_index);
        func_80067820_68420();
        func_800794F0_7A0F0(0x7F);
        InitFadeIn(6, 8);
        HuPrcSleep(7);
    } else {
        func_80067820_68420();
    }
    func_80053980_54580(camSpeed);
    omDelPrcObj(NULL);
}

void func_80067C18_68818(void) {
    while (1) {
        func_80053620_54220(&gPlayers[GwSystem.current_player_index].player_obj->coords);
        HuPrcVSleep();        
    }
}

void func_80067C6C_6886C(s32 arg0) {
    Process* temp_s0;
    Process* temp_v0;

    D_800E2030_E2C30 = func_80052E5C_53A5C();
    func_800537A0_543A0(&D_800E2034_E2C34);
    D_800F851A_F911A = 1;
    func_80078EC8_79AC8();
    temp_v0 = omAddPrcObj(func_80067C18_68818, 0x1005, 0, 0);
    omPrcSetStatBit(temp_v0, 0x20);
    HuPrcChildLink(HuPrcCurrentGet(), func_80052F70_53B70(1.0f));
    HuPrcChildWatch();
    omDelPrcObj(temp_v0);
    func_80053F7C_54B7C();
    temp_s0 = HuPrcCurrentGet();
    temp_v0 = omAddPrcObj(func_8006784C_6844C, 0x1005, 0, 0);
    temp_v0->user_data = (void*)arg0;
    omPrcSetStatBit(temp_v0, 0x80);
    HuPrcChildLink(temp_s0, temp_v0);
    HuPrcChildWatch();
    func_80078FF8_79BF8();
    D_800F851A_F911A = 0;
    func_80053F54_54B54();
}
