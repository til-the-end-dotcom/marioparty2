#include "common.h"
#include "types.h"

extern s16 D_8010C19E_155CBE_CraneGame;
extern s16 D_8010C19C_155CBC_CraneGame;
extern void *D_8010CE30_156950_CraneGame[];
extern s16 D_8010D234_156D54_CraneGame;
extern s16 D_8010C17A_155C9A_CraneGame;
extern s32 D_8010C1A4_155CC4_CraneGame;

void func_80103F38_14DA58_CraneGame(void);
void func_80108038_151B58_CraneGame(void);
void func_80109AA8_1535C8_CraneGame(void);
void func_80107EC0_1519E0_CraneGame(void);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_80102800_14C320_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_80102CFC_14C81C_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_80102D28_14C848_CraneGame);

void func_801031B8_14CCD8_CraneGame(void) {
    SprAnimKill(D_8010C19E_155CBE_CraneGame);
    SprKill(D_8010C19C_155CBC_CraneGame);
    func_80103F38_14DA58_CraneGame();
}

void func_801031EC_14CD0C_CraneGame(void) {
    if (D_8010C17A_155C9A_CraneGame < 0 && func_8008F618_90218() == 0) {
        func_80109AA8_1535C8_CraneGame();
        func_80108038_151B58_CraneGame();
        func_80107EC0_1519E0_CraneGame();
        func_801031B8_14CCD8_CraneGame();
        func_80079464_7A064();
        omOvlReturnEx(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_80103250_14CD70_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_801032C8_14CDE8_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_80103338_14CE58_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_801033E4_14CF04_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_801035C0_14D0E0_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_801038FC_14D41C_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_80103974_14D494_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_80103CB8_14D7D8_CraneGame);

void func_80103F38_14DA58_CraneGame(void) {
    HmfData *hmf = D_800FC834_FD434[D_8010C1A4_155CC4_CraneGame].hmf;
    s16 i;

    for (i = 0; i < D_800FDBCA_FE7CA; i++) {
        func_800271D8_27DD8(hmf->unk44[i]);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_80103FC8_14DAE8_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_8010422C_14DD4C_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_801043D8_14DEF8_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_801044E0_14E000_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_801046E8_14E208_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_80104854_14E374_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_80104CB0_14E7D0_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_80106268_14FD88_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_8010646C_14FF8C_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_80106568_150088_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_80106A28_150548_CraneGame);

f32 func_80106C98_1507B8_CraneGame(f32 x, f32 y) {
    f32 angle;

    if (x == 0.0 && y == 0.0) {
        angle = 0.0f;
    } else {
        angle = func_800B75A8_B81A8(y, x);
        if (angle < 0.0) {
            angle += 360.0;
        } else if (angle >= 360.0) {
            angle -= 360.0;
        }
    }
    return angle;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_80106D58_150878_CraneGame);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", D_8010C000_155B20_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_80106F00_150A20_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_80107460_150F80_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_8010755C_15107C_CraneGame);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_80107DD4_1518F4_CraneGame);

void func_80107EC0_1519E0_CraneGame(void) {
    s16 i;

    for (i = 0; i < D_8010D234_156D54_CraneGame; i++) {
        if (D_8010CE30_156950_CraneGame[i] != NULL) {
            HuMemMemoryFreePerm(D_8010CE30_156950_CraneGame[i]);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_10_CraneGame/14C320", func_80107F40_151A60_CraneGame);
