#include "common.h"

void func_80072874_73474(void);

extern Process *D_800FA6E0_FB2E0;
extern s16 D_8010276A_10336A;
extern s16 D_800FCE82_FDA82;

#include "game/window.h"
#include "game/audio.h"

// Messages of a minigame: how to play it, and the text for the other team (-1: none).
typedef struct MinigameRuleMess {
    /* 0x00 */ s16 mess;
    /* 0x02 */ s16 teamMess;
} MinigameRuleMess; // Size 0x4

extern MinigameRuleMess D_800CD050_CDC50[];
extern s16 D_800FC9B8_FD5B8;
extern s8 D_800FDEAE_FEAAE;
extern s16 D_8010270A_10330A;
s16 func_80072E58_73A58(s16 x, s16 y);
u16 func_80078EA8_79AA8(void);
s16 func_800896A0_8A2A0(s32, s16);

void func_800727F0_733F0(void) {
    GW_PLAYER *player;
    s32 i;

    for (i = 0; i < 4; i++) {
        player = &gPlayers[i];
        player->coins_mg = 0;
        player->coins_mg_bonus = 0;
    }
}

void func_80072834_73434(void) {
    D_800FA6E0_FB2E0 = omAddPrcObj(func_80072874_73474, 0x3FFF, 0x800, 0);
    omPrcSetStatBit(D_800FA6E0_FB2E0, 0xA0);
}

INCLUDE_ASM("asm/nonmatchings/733F0", func_80072874_73474);

void func_80072E20_73A20(void) {
    SprKill(D_8010276A_10336A);
    SprAnimKill(D_800FCE82_FDA82);
    omDelPrcObj(D_800FA6E0_FB2E0);
}

s16 func_80072E58_73A58(s16 x, s16 y) {
    s16 win = func_800888A8_894A8(x, y, 200, 60, 0, 8);
    TextWindow *window;
    s16 sprite;

    func_80089A7C_8A67C(win, 0);
    window = &D_800F920C_F9E0C[win];
    window->unk_29 = 0;
    window->unk_2A = 1;
    func_80089A48_8A648(win, 0);
    func_80089B2C_8A72C(win, 0);
    sprite = func_80089404_8A004(win, 0xB00D7, 0, 0, 0);
    window->unk274 = sprite;
    SprPrioSet(window->unk_6C, sprite, 1);
    SprScaleSet(window->unk_6C, sprite, 3.325f, 3.75f);
    SprAttrSet(window->unk_6C, sprite, 0x1001008);
    func_80082488_83088(window->unk_6C, sprite, 0xC0);
    func_80082450_83050(window->unk_6C, sprite, 0x10, 0x10, 0x40);
    return win;
}
