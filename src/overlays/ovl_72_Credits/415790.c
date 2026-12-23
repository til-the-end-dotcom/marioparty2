#include "common.h"
#include "types.h"

typedef struct {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ char unk1D;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ char unk22[2];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ u16 *unk28;
} UnkStruct_800CD2F8;

typedef struct {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ char unk1E;
    /* 0x1F */ u8 unk1F;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u16 unk26;
    /* 0x28 */ void *unk28;
    /* 0x2C */ void *unk2C;
    /* 0x30 */ UnkStruct_800CD2F8 *unk30;
} UnkStruct_800D1FCC;

UnkStruct_800D1FCC *func_8006985C_6A45C(s32 arg0, char *name);
void func_80104980_417910_Credits(s16);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_80102800_415790_Credits);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_801028A8_415838_Credits);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_72_Credits/415790", D_80105AB0_418A40_Credits);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_80102A90_415A20_Credits);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_80102CBC_415C4C_Credits);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_80102D6C_415CFC_Credits);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_80102F10_415EA0_Credits);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_8010371C_4166AC_Credits);

void func_80103920_4168B0_Credits(s32 arg0, char *name) {
    func_8006985C_6A45C(arg0, name);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_8010393C_4168CC_Credits);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_80103960_4168F0_Credits);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_80103FA4_416F34_Credits);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_80104248_4171D8_Credits);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_80104480_417410_Credits);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_801047E8_417778_Credits);

void func_80104980_417910_Credits(s16 arg0) {
    SprKill(arg0);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_801049A0_417930_Credits);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_72_Credits/415790", func_80104D44_417CD4_Credits);
