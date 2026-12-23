#include "common.h"
#include "game/mgobj.h"
#include "types.h"
extern f32 D_8010105C_101C5C;
extern f32 D_80101300_101F00;
void func_8000C004_CC04(omObjData *);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", D_8010C960_19B500_BobsledRun);

extern u16 D_8010C9FA_19B59A_BobsledRun[];

void func_80102D4C_1918EC_BobsledRun(void);
void func_801059F8_194598_BobsledRun(s16, s16);
extern s16 D_8010C9F6_19B596_BobsledRun;
extern s16 D_8010C9F8_19B598_BobsledRun;
void func_8001A340_1AF40(s16 id, f32 r, f32 g, f32 b);
extern u16 D_8010C9FC_19B59C_BobsledRun[];

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_80102800_1913A0_BobsledRun);

void func_80102D4C_1918EC_BobsledRun(void) {
    if (func_8008F618_90218() == 0) {
        omOvlReturnEx(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_80102D78_191918_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_80102EE0_191A80_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_801038C4_192464_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_80103B4C_1926EC_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_80103DDC_19297C_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_80103F24_192AC4_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_80104084_192C24_BobsledRun);

void func_80104490_193030_BobsledRun(omObjData *obj) {
    MgObjWork *work;

    D_80101300_101F00 = D_8010105C_101C5C = 0.8f;
    obj->model[0] = func_80018A30_19630(0x290004, 0x220D9);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    func_80029714_2A314(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = func_80027154_27D54(sizeof(MgObjWork), 0x7918);
    obj->data = work;
    func_800B0EF0_B1AF0(work, 0, sizeof(MgObjWork));
    obj->func = NULL;
    work->unk03 = 1;
    func_8000C004_CC04(obj);
    func_8000BE8C_CA8C(obj, 0.1f);
    func_8000BEA4_CAA4(obj, 25.0f);
    work->unk04 = 2;
    func_8000BFF0_CBF0(obj);
}

void func_80104578_193118_BobsledRun(omObjData *obj) {
    MgObjWork *work;

    D_80101300_101F00 = D_8010105C_101C5C = 0.8f;
    obj->model[0] = func_80018A30_19630(0x290005, 0x220D9);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    func_80029714_2A314(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = func_80027154_27D54(sizeof(MgObjWork), 0x7918);
    obj->data = work;
    func_800B0EF0_B1AF0(work, 0, sizeof(MgObjWork));
    obj->func = NULL;
    work->unk03 = 1;
    func_8000C004_CC04(obj);
    func_8000BE8C_CA8C(obj, 0.1f);
    func_8000BEA4_CAA4(obj, 25.0f);
    work->unk04 = 3;
    func_8000BFF0_CBF0(obj);
}

void func_80104660_193200_BobsledRun(omObjData *obj) {
    MgObjWork *work;

    D_80101300_101F00 = D_8010105C_101C5C = 0.8f;
    obj->model[0] = func_80018A30_19630(0x290006, 0x220D9);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    func_80029714_2A314(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    work = func_80027154_27D54(sizeof(MgObjWork), 0x7918);
    obj->data = work;
    func_800B0EF0_B1AF0(work, 0, sizeof(MgObjWork));
    obj->func = NULL;
    work->unk03 = 1;
    func_8000C004_CC04(obj);
    func_8000BE8C_CA8C(obj, 0.1f);
    func_8000BEA4_CAA4(obj, 25.0f);
    work->unk04 = 4;
    func_8000BFF0_CBF0(obj);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_80104748_1932E8_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_80104820_1933C0_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_80104BE0_193780_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_80104EAC_193A4C_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_801050F8_193C98_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_801051BC_193D5C_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_80105344_193EE4_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_801054D0_194070_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_8010557C_19411C_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_8010562C_1941CC_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_80105720_1942C0_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_80105770_194310_BobsledRun);

void func_801059F8_194598_BobsledRun(s16 index, s16 time) {
    s16 grp = D_8010C9FA_19B59A_BobsledRun[index];
    s16 digit;
    s16 rem;

    SprAttrReset(grp, 0, 0x8000);
    digit = time / 3600;
    func_800822A8_82EA8(grp, 0, digit, 0);
    func_8008225C_82E5C(grp, 0, 1);
    time = time - digit * 3600;
    SprAttrReset(grp, 1, 0x8000);
    func_800822A8_82EA8(grp, 1, 10, 0);
    func_8008225C_82E5C(grp, 1, 1);
    SprAttrReset(grp, 2, 0x8000);
    digit = time / 600;
    func_800822A8_82EA8(grp, 2, digit, 0);
    func_8008225C_82E5C(grp, 2, 1);
    time -= digit * 600;
    digit = time / 60;
    rem = digit;
    SprAttrReset(grp, 3, 0x8000);
    func_800822A8_82EA8(grp, 3, rem, 0);
    func_8008225C_82E5C(grp, 3, 1);
    rem = time * 100 / 60 - digit * 100;
    SprAttrReset(grp, 4, 0x8000);
    func_800822A8_82EA8(grp, 4, 11, 0);
    func_8008225C_82E5C(grp, 4, 1);
    SprAttrReset(grp, 5, 0x8000);
    digit = rem / 10;
    func_800822A8_82EA8(grp, 5, digit, 0);
    func_8008225C_82E5C(grp, 5, 1);
    digit = rem % 10;
    SprAttrReset(grp, 6, 0x8000);
    func_800822A8_82EA8(grp, 6, digit, 0);
    func_8008225C_82E5C(grp, 6, 1);
}

void func_80105CF0_194890_BobsledRun(void) {
    void *temp_v0;

    temp_v0 = DataRead(0x43);
    D_8010C9F6_19B596_BobsledRun = SprAnimRead(temp_v0);
    DataClose(temp_v0);
}

void func_80105D30_1948D0_BobsledRun(void) {
    void *data;

    data = DataRead(0x43);
    D_8010C9F8_19B598_BobsledRun = SprAnimRead(data);
    DataClose(data);
    func_8001A340_1AF40(D_8010C9F8_19B598_BobsledRun, 0.0f, 1.0f, 0.0f);
}

s16 func_80105D88_194928_BobsledRun(s32 x, s32 y) {
    s16 grp;
    s16 pos;
    s16 i;

    grp = D_8010C9FA_19B59A_BobsledRun[0] = SprCreate(7, 5);
    SprAnimSet(grp, 0, D_8010C9F6_19B596_BobsledRun, 0);
    SprAttrReset(grp, 0, 0xFFFF);
    SprAttrSet(grp, 0, 0x8000);
    SprPosSet(grp, 0, x - 16, y);
    SprPrioSet(grp, 0, 1);
    pos = 4;
    for (i = 1; i < 7; i++) {
        SprPrioSet(grp, i, 1);
        SprAnimSet(grp, i, D_8010C9F6_19B596_BobsledRun, 0);
        SprPosSet(grp, i, pos, 0);
        SprAttrReset(grp, i, 0xFFFF);
        SprAttrSet(grp, i, 0x8000);
        if (i == 3) {
            pos += 8;
        } else {
            pos += 12;
        }
        func_800824F4_830F4(grp, i, 0);
    }
    SprAttrReset(grp, 2, 0x8000);
    return grp;
}

s16 func_80105F38_194AD8_BobsledRun(s32 x, s32 y) {
    s16 grp;
    s16 pos;
    s16 i;

    grp = D_8010C9FC_19B59C_BobsledRun[0] = SprCreate(7, 5);
    SprAnimSet(grp, 0, D_8010C9F8_19B598_BobsledRun, 0);
    SprAttrReset(grp, 0, 0xFFFF);
    SprAttrSet(grp, 0, 0x8000);
    SprPosSet(grp, 0, x - 16, y);
    SprPrioSet(grp, 0, 1);
    pos = 4;
    for (i = 1; i < 7; i++) {
        SprPrioSet(grp, i, 1);
        SprAnimSet(grp, i, D_8010C9F8_19B598_BobsledRun, 0);
        SprPosSet(grp, i, pos, 0);
        SprAttrReset(grp, i, 0xFFFF);
        SprAttrSet(grp, i, 0x8000);
        if (i == 3) {
            pos += 8;
        } else {
            pos += 12;
        }
        func_800824F4_830F4(grp, i, 0);
    }
    SprAttrReset(grp, 2, 0x8000);
    return grp;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_801060E8_194C88_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_80106438_194FD8_BobsledRun);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_19_BobsledRun/1913A0", func_801064F0_195090_BobsledRun);
