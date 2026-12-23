#include "common.h"
#include "game/board.h"
#include "game/sprite.h"

void func_8005E6E4_5F2E4(void);
void func_80067558_68158(void);
f32 func_80052E5C_53A5C(void);
void func_800537A0_543A0(Vec2f *arg0);
void func_800E6FCC_shared_board(void);
void func_80067C18_68818(void);
void func_8006784C_6844C(void);
void func_80053F54_54B54(void);

extern Object* D_800E2020_E2C20[];
extern f32 D_800E2030_E2C30;
extern Vec2f D_800E2034_E2C34;

INCLUDE_ASM("asm/nonmatchings/67FA0", func_800673A0_67FA0);

void func_800674BC_680BC(void) {
    func_8005E6E4_5F2E4();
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

INCLUDE_ASM("asm/nonmatchings/67FA0", func_8006784C_6844C);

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
