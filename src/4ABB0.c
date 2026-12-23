#include "common.h"
#include "game/board.h"
#include "enums.h"

#define UNK_SIZE 4
#define UNK_SIZE2 2

typedef struct ItemSlotEntry {
    /* 0x00 */ s16 obj;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 w;
    /* 0x08 */ s16 h;
} ItemSlotEntry;

typedef struct ItemRect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} ItemRect;

typedef struct ItemRectTable {
    ItemRect *rects[6];
} ItemRectTable; // sizeof 0x18

typedef struct MinigameListTable {
    u8 *lists[6];
} MinigameListTable; // sizeof 0x18

typedef struct UnkSize10 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 curPlayerNo;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ char unk_0C[4];
} UnkSize10;

void func_8004B65C_4C25C(void);
void func_8004FA40_50640(s32);
void func_8004BBFC_4C7FC(void);
void func_8004B214_4BE14(void);
void func_8004BE4C_4CA4C(void);
void func_8004C3CC_4CFCC(s32 arg0, s32 arg1);
s32 func_800600C0_60CC0(s32 playerNo);
s32 func_800609D8_615D8(void);
void func_80060034_60C34(u32 playerNo, s32 turnStatus);
s32 func_80060210_60E10(s32 arg0);
void func_80060B04_61704(void);
void func_80060D94_61994(void);
void func_8004AC60_4B860(void);
void func_8008D530_8E130(s16, u8, u8, u8);
void func_8008AD84_8B984(void);
void func_80067E6C_68A6C(s32);
void func_8004FDE0_509E0(void);
void func_8004A9EC_4B5EC(void);

extern ItemSlotEntry D_800DF660_E0260[5];
extern omObjData *D_800DF6BC_E02BC;
extern s16 D_800DF6C8_E02C8;
extern s16 D_800DF6C6_E02C6;
extern s16 D_800DF6CC_E02CC;
extern s16 D_800DF6CA_E02CA;
extern s16 D_800DF6E0_E02E0[4];
extern omObjData *D_800DF6F8_E02F8[4];
extern s16 D_800DF6E8_E02E8[4][2];
extern u8 D_800DF708_E0308;
extern u32 D_800FDC6C_FE86C;
extern u32 D_800CBDC4_CC9C4;
extern u8 D_800CBD68_CC968[];
extern s8 D_800DF6C5_E02C5;
extern u8 D_800CBD60_CC960[];
extern u16 D_8010163C_10223C[];
extern u8 D_800CBD10_CC910[];
extern s8 D_800DF6C0_E02C0[];
extern s8 D_800DF698_E0298[][5];
extern s8 D_800DF6B6_E02B6[];
extern const ItemRectTable D_800D26E8_D32E8;
extern const MinigameListTable D_800D2700_D3300;
extern u8 D_800CBDC8_CC9C8[];
extern u8 D_800CBD77_CC977[];
extern u8 D_800CBD18_CC918[];
extern s8 D_800CBD70_CC970[][2];
s32 func_80060A1C_6161C(void);
s16 func_80068040_68C40(s16);

extern s8 D_800DF6CE_E02CE[];
extern s8 D_800DF6D3_E02D3;
extern Vec2f D_800CBDD0_CC9D0[];
void func_800537F8_543F8(Vec *, Vec2f *);
s32 func_8004FDD0_509D0(void);

void func_80049FB0_4ABB0(void) {
    if (D_800FDC6C_FE86C >= (D_800CBDC4_CC9C4 + 4)) {
        func_8007959C_7A19C(0x324);
        D_800CBDC4_CC9C4 = D_800FDC6C_FE86C;
    }
}

//same as func_800DED3C_F295C_shared_board in mp3
void func_80049FFC_4ABFC(omObjData *obj) {
    ItemSlotEntry *slot;
    s32 i;

    switch (obj->work[0]) {
        case 0:
            obj->trans.y += 16.0f;
            for (i = 0; i < D_800CBD10_CC910[D_800DF6C5_E02C5]; i++) {
                slot = &D_800DF660_E0260[i];
                func_800896DC_8A2DC(slot->obj, slot->x + slot->w / 2, (s32)-obj->trans.y + slot->y + slot->h / 2);
            }
            SprPosSet(D_800DF6C6_E02C6, 0, 0xA0, (s32)-obj->trans.y + D_800DF660_E0260[0].y + D_800CBD60_CC960[D_800DF6C5_E02C5]);
            if (obj->trans.y > 218.0f) {
                func_80049FB0_4ABB0();
                obj->work[0] = 1;
                obj->scale.x = 1.0f;
                obj->scale.z = -1.0f;
                obj->scale.y = 0.0f;
                obj->work[1] = 0;
                obj->work[2] = func_8005A358_5AF58(D_800CBD10_CC910[D_800DF6C5_E02C5]);
                obj->work[3] = 0;
                func_8004AC60_4B860();
            }
            break;
        case 1:
            obj->scale.z += obj->scale.x;
            if (obj->scale.z >= 1.0f) {
                if (obj->work[3] != 0 && obj->scale.x <= 0.08f) {
                    obj->work[3]--;
                }
                obj->scale.z -= 1.0f;
                if (obj->scale.y == 0.0f) {
                    obj->work[1]++;
                    obj->work[1] %= D_800CBD10_CC910[D_800DF6C5_E02C5];
                } else {
                    obj->work[1]--;
                    if (obj->work[1] >= 0x80) {
                        obj->work[1] = D_800CBD10_CC910[D_800DF6C5_E02C5] - 1;
                    }
                }
                func_80049FB0_4ABB0();
            }
            for (i = 0; i < D_800CBD10_CC910[D_800DF6C5_E02C5]; i++) {
                slot = &D_800DF660_E0260[i];
                if (i == obj->work[1]) {
                    func_8008D530_8E130(slot->obj, 0, 200, 0);
                    func_80089B2C_8A72C(slot->obj, 0x100);
                    func_80089A7C_8A67C(slot->obj, 9000);
                } else {
                    func_8008D530_8E130(slot->obj, 0x40, 0x40, 0x80);
                    func_80089B2C_8A72C(slot->obj, 0);
                    func_80089A7C_8A67C(slot->obj, 10000);
                }
            }
            if (obj->work[1] == obj->work[2] || obj->scale.x < 1.0f) {
                obj->scale.x -= 0.02;
            }
            if (obj->scale.x <= 0.08f) {
                obj->scale.x = 0.08f;
                if (obj->work[1] == obj->work[2] && obj->work[3] == 0 && obj->scale.z + obj->scale.x >= 1.0f) {
                    if ((rand8() & 0xF) != 0 || obj->scale.y == 1.0f || obj->work[1] == 0) {
                        if (GwSystem.unk_25 == 0 || GwSystem.current_board_index == 8) {
                            func_8007959C_7A19C(0x325);
                        } else {
                            func_8007959C_7A19C(0x374);
                        }
                        obj->work[0] = 2;
                        obj->work[3] = 60;
                        func_8008AD84_8B984();
                        func_8008AD44_8B944(D_800DF660_E0260[obj->work[1]].obj);
                        func_800890CC_89CCC(D_800DF660_E0260[obj->work[1]].obj, D_800DF6C0_E02C0[obj->work[1]] + 0x3D8, -2, 4);
                        switch (D_800DF6C0_E02C0[obj->work[1]]) {
                            case 25:
                            case 36:
                            case 56:
                            case 71:
                            case 72:
                                func_80089C78_8A878(D_800DF660_E0260[obj->work[1]].obj, 4);
                                break;
                            default:
                                func_80089C78_8A878(D_800DF660_E0260[obj->work[1]].obj, 1);
                                break;
                        }
                        func_80089DA0_8A9A0(D_800DF660_E0260[obj->work[1]].obj, 0xA0, 0xA0, 0xA0);
                        func_8008D530_8E130(D_800DF660_E0260[obj->work[1]].obj, 0xFE, 0xFF, 0xD0);
                        func_80089A48_8A648(D_800DF660_E0260[obj->work[1]].obj, 0);
                    } else {
                        obj->scale.y = 1.0f;
                        obj->work[2]--;
                        if (obj->work[2] >= 0x80) {
                            obj->work[2] = D_800CBD10_CC910[D_800DF6C5_E02C5] - 1;
                        }
                    }
                }
            }
            break;
        case 2:
            if (obj->work[3] != 0) {
                obj->work[3]--;
            } else {
                D_800DF698_E0298[D_800DF6C5_E02C5][D_800DF6B6_E02B6[D_800DF6C5_E02C5]] = D_800DF6C0_E02C0[obj->work[2]];
                D_800DF6B6_E02B6[D_800DF6C5_E02C5]++;
                D_800DF6B6_E02B6[D_800DF6C5_E02C5] %= D_800CBD18_CC918[D_800DF6C5_E02C5];
                func_80067E6C_68A6C(D_800DF6C0_E02C0[obj->work[2]]);
                if (GwSystem.current_board_index != 8) {
                    func_8004FDE0_509E0();
                    func_8004A9EC_4B5EC();
                }
            }
            obj->rot.z += 1.0f;
            if (obj->rot.z >= 13.0f) {
                obj->rot.z -= 13.0f;
            }
            break;
    }
    if (D_800DF6CA_E02CA != -1) {
        for (i = 0; !(obj->rot.z < *D_800CBD70_CC970[i]); i++) {
        }
        SprPosSet(D_800DF6CA_E02CA, 0, D_800CBD70_CC970[i][1] + 0x32, D_800CBD68_CC968[D_800DF6C5_E02C5] + obj->work[1] * 0x14);
    }
}

void func_8004A908_4B508(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 5; j++) {
            D_800DF698_E0298[i][j] = -1;
        }
        D_800DF6B6_E02B6[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        D_800DF6CE_E02CE[i] = -1;
    }
    D_800DF6D3_E02D3 = 0;
}

void func_8004A98C_4B58C(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_800DF660_E0260); i++) {
        D_800DF660_E0260[i].obj = -1;
    }

    D_800DF6BC_E02BC = NULL;
    D_800DF6C8_E02C8 = -1;
    D_800DF6C6_E02C6 = -1;
    D_800DF6CC_E02CC = -1;
    D_800DF6CA_E02CA = -1;
}

void func_8004A9EC_4B5EC(void) {
    ItemSlotEntry *entry;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_800DF660_E0260); i++) {
        entry = &D_800DF660_E0260[i];
        if (entry->obj != -1) {
            func_8008CCA8_8D8A8(entry->obj);
            entry->obj = -1;
        }
    }

    if (D_800DF6BC_E02BC != NULL) {
        omDelObj(D_800DF6BC_E02BC);
        D_800DF6BC_E02BC = NULL;
    }

    if (D_800DF6C6_E02C6 != -1) {
        SprKill(D_800DF6C6_E02C6);
        D_800DF6C6_E02C6 = -1;
    }

    if (D_800DF6C8_E02C8 != -1) {
        SprAnimKill(D_800DF6C8_E02C8);
        D_800DF6C8_E02C8 = -1;
    }

    if (D_800DF6CA_E02CA != -1) {
        SprKill(D_800DF6CA_E02CA);
        D_800DF6CA_E02CA = -1;
    }

    if (D_800DF6CC_E02CC != -1) {
        SprAnimKill(D_800DF6CC_E02CC);
        D_800DF6CC_E02CC = -1;
    }
}

void func_8004AB24_4B724(void) {
    void *data;

    if (D_800DF6C6_E02C6 == -1) {
        D_800DF6C6_E02C6 = SprCreate(1, 5);
        data = DataRead(0xA0165);
        D_800DF6C8_E02C8 = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(D_800DF6C6_E02C6, 0, D_800DF6C8_E02C8, 0);
        SprPrioSet(D_800DF6C6_E02C6, 0, 0x4770);
        SprAttrSet(D_800DF6C6_E02C6, 0, 0x1000);
        SprPosSet(D_800DF6C6_E02C6, 0, 0xA0, D_800CBD60_CC960[D_800DF6C5_E02C5] + D_800DF660_E0260[0].y);
        if (rand8() & 1) {
            func_80082450_83050(D_800DF6C6_E02C6, 0, 0x35, 0x9D, 0xE6);
        } else {
            func_80082450_83050(D_800DF6C6_E02C6, 0, 0xAD, 0x71, 0xFE);
        }
    }
}

void func_8004AC60_4B860(void) {
    void *data;

    if (D_800DF6CA_E02CA == -1) {
        D_800DF6CA_E02CA = SprCreate(1, 5);
        data = DataRead(0xA001B);
        D_800DF6CC_E02CC = SprAnimRead(data);
        DataClose(data);
        SprAnimSet(D_800DF6CA_E02CA, 0, D_800DF6CC_E02CC, 0);
        SprPrioSet(D_800DF6CA_E02CA, 0, 0x100);
        SprAttrSet(D_800DF6CA_E02CA, 0, 0x1000);
        SprPosSet(D_800DF6CA_E02CA, 0, 0x32, D_800CBD68_CC968[D_800DF6C5_E02C5]);
    }
}

INCLUDE_RODATA("asm/nonmatchings/4ABB0", D_800D26E8_D32E8);

INCLUDE_RODATA("asm/nonmatchings/4ABB0", D_800D2700_D3300);

void func_8004AD34_4B934(s32 arg0) {
    ItemRectTable rectTable;
    MinigameListTable listTable;
    ItemSlotEntry *entry;
    omObjData *obj;
    s32 category;
    s32 i;
    s32 j;
    s32 k;

    rectTable = D_800D26E8_D32E8;
    listTable = D_800D2700_D3300;

    switch (arg0) {
        case -1:
            category = func_80060A1C_6161C();
            if (category == -1) {
                category = 3;
            }
            break;
        case 0:
        default:
            category = 3;
            break;
        case 1:
            category = 4;
            break;
        case 2:
            category = 5;
            break;
    }

    D_800DF6C5_E02C5 = category;

    for (i = 0; i < D_800CBD10_CC910[category]; i++) {
        entry = &D_800DF660_E0260[i];
        entry->x = rectTable.rects[category][i].x;
        entry->y = rectTable.rects[category][i].y;
        entry->w = rectTable.rects[category][i].w;
        entry->h = rectTable.rects[category][i].h;
        entry->obj = func_800888A8_894A8(entry->x + entry->w / 2, entry->y + entry->h / 2, entry->w, entry->h, 0, 4);
        func_80089A7C_8A67C(entry->obj, 0x2328);
        func_8008D88C_8E48C(entry->obj);
        func_800898F0_8A4F0(entry->obj, entry->w / 2, entry->h / 2);
        func_80089B2C_8A72C(entry->obj, 0);

        while (1) {
            D_800DF6C0_E02C0[i] = listTable.lists[category][func_8005A358_5AF58(D_800CBDC8_CC9C8[category])];

            for (j = 0; j < i; j++) {
                if (j == i) {
                    continue;
                }
                if (D_800DF6C0_E02C0[j] == D_800DF6C0_E02C0[i]) {
                    break;
                }
            }
            if (j != i) {
                continue;
            }

            for (k = 0; k < D_800CBD18_CC918[category]; k++) {
                if (D_800DF6C0_E02C0[i] == (s8)D_800DF698_E0298[category][k]) {
                    break;
                }
            }
            if (k != D_800CBD18_CC918[category]) {
                continue;
            }

            switch (GwSystem.current_game_length) {
                case 0:
                    if (GwSystem.current_turn > 5) {
                        break;
                    }
                case 1:
                    if (GwSystem.current_turn > 20) {
                        break;
                    }
                case 2:
                    if (GwSystem.current_turn > 35) {
                        break;
                    }
                    switch (D_800DF6C0_E02C0[i]) {
                        case 0x19:
                        case 0x24:
                        case 0x38:
                        case 0x47:
                        case 0x48:
                            continue;
                    }
                    break;
            }

            switch (D_800DF6C0_E02C0[i]) {
                case 0x10:
                case 0x23:
                    if (func_80068040_68C40(D_800DF6C0_E02C0[i] - 1) == 0) {
                        continue;
                    }
                    break;
            }
            break;
        }

        func_8008AD84_8B984();
        func_800890CC_89CCC(entry->obj, D_800DF6C0_E02C0[i] + 0x3D8, -2, 4);
        func_80089C78_8A878(entry->obj, D_800CBD77_CC977[D_800DF6C0_E02C0[i]]);
        func_80089A48_8A648(entry->obj, 0);
    }

    obj = omAddObj(-0x8000, 0, 0, -1, func_80049FFC_4ABFC);
    D_800DF6BC_E02BC = obj;
    obj->work[0] = 3;
    obj->trans.y = 0.0f;
    obj->rot.z = 0.0f;
    func_8004AB24_4B724();
}

void func_8004B214_4BE14(void) {
    D_800DF6BC_E02BC->work[0] = 0;
}

void func_8004B224_4BE24(u8 *output, s32 count) {
    s8 pool[256];
    s32 i;
    s32 j;
    s32 randIndex;

    for (i = 0; i <= count; i++) {
        pool[i] = i;
    }

    for (i = 0; i <= count; i++) {
        randIndex = func_8005A358_5AF58((f32)(count - i + 1));
        output[i] = pool[randIndex];

        /* Remove picked element by shifting the rest down */
        for (j = randIndex; j < count; j++) {
            pool[j] = pool[j + 1];
        }
    }
}

void func_8004B304_4BF04(u8 *outSpaceTypes) {
    s32 redAssignmentFlags[MB_MAX_PLAYERS];
    u8 shuffledOrder[MB_MAX_PLAYERS];
    s32 greenCount;
    s32 blueCount;
    s32 i;
    s32 greenIndex;
    s32 randPercent;

    /* Zero out redAssignmentFlags array */
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        redAssignmentFlags[i] = 0;
    }

    /* Count how many players are BLUE and HAPPENING */
    greenCount = 0;
    blueCount = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (func_800600C0_60CC0(i) == SPACE_BLUE) {
            blueCount++;
        } else if (func_800600C0_60CC0(i) != SPACE_RED) {
            greenCount += func_800600C0_60CC0(i) == SPACE_GREEN;
        }
    }

    randPercent = func_8005A358_5AF58(100.0f);

    /* Decide which green slots become SPACE_RED */
    switch (greenCount) {
        case 1:
            switch (blueCount) {
                case 3:
                    if (randPercent < 20) {
                        redAssignmentFlags[0] = 1;
                    }
                    break;
                case 2:
                    if (randPercent < 60) {
                        redAssignmentFlags[0] = 1;
                    }
                    break;
                case 1:
                    if (randPercent < 50) {
                        redAssignmentFlags[0] = 1;
                    }
                    break;
                case 0:
                    if (randPercent < 70) {
                        redAssignmentFlags[0] = 1;
                    }
                    break;
            }
            break;

        case 2:
            switch (blueCount) {
                case 2:
                    if (randPercent < 15) {
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent < 30) {
                        redAssignmentFlags[1] = 1;
                    }
                    break;
                case 1:
                    if (randPercent < 20) {
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent < 80) {
                        redAssignmentFlags[1] = 1;
                    }
                    break;
                case 0:
                    if (randPercent < 70) {
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent < 85) {
                        redAssignmentFlags[1] = 1;
                    }
                    break;
            }
            break;

        case 3:
            switch (blueCount) {
                case 1:
                    if (randPercent < 10) {
                        redAssignmentFlags[2] = 1;
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent < 30) {
                        redAssignmentFlags[2] = 1;
                        redAssignmentFlags[1] = 1;
                    } else if (randPercent < 40) {
                        redAssignmentFlags[2] = 1;
                    }
                    break;
                case 0:
                    if (randPercent < 60) {
                        redAssignmentFlags[2] = 1;
                        redAssignmentFlags[1] = 1;
                        redAssignmentFlags[0] = 1;
                    } else if (randPercent < 70) {
                        redAssignmentFlags[2] = 1;
                        redAssignmentFlags[1] = 1;
                    } else if (randPercent < 90) {
                        redAssignmentFlags[2] = 1;
                    }
                    break;
            }
            break;

        case 4:
            if (randPercent < 25) {
                redAssignmentFlags[3] = 1;
                redAssignmentFlags[2] = 1;
                redAssignmentFlags[1] = 1;
                redAssignmentFlags[0] = 1;
            } else if (randPercent < 35) {
                redAssignmentFlags[3] = 1;
                redAssignmentFlags[2] = 1;
                redAssignmentFlags[1] = 1;
            } else if (randPercent < 60) {
                redAssignmentFlags[3] = 1;
                redAssignmentFlags[2] = 1;
            } else if (randPercent < 75) {
                redAssignmentFlags[3] = 1;
            }
            break;
    }

    /* Shuffle Happening player indices */
    func_8004B224_4BE24(shuffledOrder, greenCount - 1);

    greenIndex = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        switch (func_800600C0_60CC0(i)) {
            case SPACE_RED:
                outSpaceTypes[i] = SPACE_RED;
                break;
            case SPACE_BLUE:
                outSpaceTypes[i] = SPACE_BLUE;
                break;
            case SPACE_GREEN:
                if (redAssignmentFlags[shuffledOrder[greenIndex++]] == FALSE) {
                    outSpaceTypes[i] = SPACE_BLUE;
                } else {
                    outSpaceTypes[i] = SPACE_RED;
                }
                break;
        }
    }
}

void func_8004B65C_4C25C(void) {
    u8 isActive[4];
    u8 status[4];
    s32 *state = HuPrcCurrentGet()->user_data;
    s32 i;
    s32 j;

    while (TRUE) {
        switch (*state) {
            case 0:
                func_80060210_60E10(4);
                *state = 10;
                break;
            case 10:
                if (func_800609D8_615D8() == 0) {
                    *state = 11;
                }
                break;
            case 11:
                j = FALSE;
                for (i = 0; i < 4; i++) {
                    if (func_800600C0_60CC0(i) == 4) {
                        j = TRUE;
                        isActive[i] = TRUE;
                    } else {
                        isActive[i] = FALSE;
                    }
                }
                if (j) {
                    *state = 12;
                } else {
                    *state = 1;
                }
                break;
            case 12:
                func_8004B304_4BF04(status);
                func_8007959C_7A19C(0x353);
                for (i = 0; i < 24; i++) {
                    for (j = 0; j < 4; j++) {
                        if (isActive[j]) {
                            func_80060034_60C34(j, i + 5);
                        }
                    }
                    HuPrcVSleep();
                }
                for (i = 0; i < 4; i++) {
                    if (func_800600C0_60CC0(i) != status[i]) {
                        func_80060034_60C34(i, status[i]);
                    }
                }
                *state = 1;
                break;
            case 1:
                if (func_800609D8_615D8() == 0) {
                    HuPrcSleep(1);
                    func_8004FA40_50640(0);
                    HuPrcSleep(5);
                    (*state)++;
                }
                break;
            case 2:
                func_80060210_60E10(2);
                func_80060B04_61704();
                (*state)++;
                break;
            case 3:
                if (func_800609D8_615D8() != 0) {
                    break;
                }
                for (i = 0; i < 4; i++) {
                    if (!(gPlayers[i].flags & 1)) {
                        break;
                    }
                }
                if (i != 4) {
                    for (i = 0; i < 4; i++) {
                        if ((D_8010163C_10223C[gPlayers[i].port] & 0x8000) && !(gPlayers[i].flags & 1)) {
                            break;
                        }
                    }
                    if (i == 4) {
                        break;
                    }
                }
                if (func_80060A1C_6161C() != -1) {
                    func_8004B214_4BE14();
                    func_80060210_60E10(5);
                } else {
                    func_80067E6C_68A6C(-1);
                }
                (*state)++;
                break;
            case 4:
                if (func_80060A1C_6161C() == -1 || func_8004FDD0_509D0() == 0) {
                    func_80060D94_61994();
                    omDelPrcObj(NULL);
                }
                break;
        }
        HuPrcVSleep();
    }
}

Process *func_8004B974_4C574(void) {
    Process *proc;
    UnkSize10 *data;

    proc = omAddPrcObj(&func_8004B65C_4C25C, 0, 0x2000, 0x40);
    data = HuMemMemoryAlloc(proc->heap, sizeof(UnkSize10));
    proc->user_data = data;
    data->unk_00 = 0;
    return proc;
}

void func_8004B9C4_4C5C4(void) {
    UnkSize10 *work = HuPrcCurrentGet()->user_data;

    while (1) {
        switch (work->unk_00) {
            case 0:
                func_80060210_60E10(work->curPlayerNo + 6);
                func_8004FA40_50640(work->unk_08);
                work->unk_00++;
                break;
            case 1:
                if (func_800609D8_615D8() == 0 &&
                    (((D_8010163C_10223C[gPlayers[work->curPlayerNo].port] & A_BUTTON) && !(gPlayers[work->curPlayerNo].flags & 1)) ||
                     (gPlayers[work->curPlayerNo].flags & 1))) {
                    func_8004B214_4BE14();
                    func_80060210_60E10(5);
                    work->unk_00++;
                }
                break;
            case 2:
                if (D_800DF6C6_E02C6 == -1) {
                    omDelPrcObj(NULL);
                }
                break;
        }
        HuPrcVSleep();
    }
}

Process *func_8004BB2C_4C72C(s32 playerNo) {
    Process *process = omAddPrcObj(func_8004B9C4_4C5C4, 0, 0x2000, 0x40);
    UnkSize10 *work = HuMemMemoryAlloc(process->heap, sizeof(UnkSize10));

    process->user_data = work;
    work->unk_00 = 0;
    work->curPlayerNo = playerNo;
    work->unk_08 = 1;
    return process;
}

Process *func_8004BB94_4C794(s32 playerNo) {
    Process *process = omAddPrcObj(func_8004B9C4_4C5C4, 0, 0x2000, 0x40);
    UnkSize10 *work = HuMemMemoryAlloc(process->heap, sizeof(UnkSize10));

    process->user_data = work;
    work->unk_00 = 0;
    work->curPlayerNo = playerNo;
    work->unk_08 = 3;
    return process;
}

void func_8004BBFC_4C7FC(void) {
    UnkSize10 *work = HuPrcCurrentGet()->user_data;
    s32 i;

    while (1) {
        switch (work->unk_00) {
            case 0:
                func_80060210_60E10(4);
                HuPrcSleep(20);
                work->unk_00++;
                break;
            case 1:
                if (func_800609D8_615D8() == 0) {
                    HuPrcSleep(1);
                    func_8004FA40_50640(work->unk_08);
                    HuPrcSleep(5);
                    work->unk_00++;
                }
                /* fallthrough */
            case 2:
                func_80060210_60E10(2);
                func_80060B04_61704();
                work->unk_00++;
                break;
            case 3:
                if (func_800609D8_615D8() == 0) {
                    for (i = 0; i < MB_MAX_PLAYERS; i++) {
                        if (!(gPlayers[i].flags & 1)) {
                            break;
                        }
                    }
                    if (i == MB_MAX_PLAYERS) {
                        func_8004B214_4BE14();
                        func_80060210_60E10(5);
                        work->unk_00++;
                        break;
                    }
                    for (i = 0; i < MB_MAX_PLAYERS; i++) {
                        if ((D_8010163C_10223C[gPlayers[i].port] & A_BUTTON) && !(gPlayers[i].flags & 1)) {
                            break;
                        }
                    }
                    if (i != MB_MAX_PLAYERS) {
                        func_8004B214_4BE14();
                        func_80060210_60E10(5);
                        work->unk_00++;
                        break;
                    }
                }
                break;
            case 4:
                if (D_800DF6C6_E02C6 == -1) {
                    func_80060D94_61994();
                    omDelPrcObj(NULL);
                }
                break;
        }
        HuPrcVSleep();
    }
}

Process *func_8004BDE4_4C9E4(s32 playerNo) {
    Process *process = omAddPrcObj(func_8004BBFC_4C7FC, 0, 0x2000, 0x40);
    UnkSize10 *work = HuMemMemoryAlloc(process->heap, sizeof(UnkSize10));

    process->user_data = work;
    work->unk_00 = 0;
    work->curPlayerNo = playerNo;
    work->unk_08 = 2;
    return process;
}

void func_8004BE4C_4CA4C(void) {
    u8 happeningPlayers[MB_MAX_PLAYERS];
    u8 spaceTypes[MB_MAX_PLAYERS];
    s32 i;
    s32 j;
    s32 *temp_s3;

    temp_s3 = HuPrcCurrentGet()->user_data;

    while (1) {
        switch (*temp_s3) {
            case 10:
                if (func_800609D8_615D8() == 0) {
                    *temp_s3 = 0xB;
                }
                break;
            case 11:
                for (j = 0, i = 0; i < MB_MAX_PLAYERS; i++) {
                    if (func_800600C0_60CC0(i) == SPACE_HAPPENING) {
                        j = 1;
                        happeningPlayers[i] = 1;
                    } else {
                        happeningPlayers[i] = 0;
                    }
                }
                if (j == 0) {
                    *temp_s3 = 1;
                } else {
                    *temp_s3 = 0xC;
                }
                break;
            case 12:
                func_8004B304_4BF04(spaceTypes);
                func_8007959C_7A19C(0x353);
                for (i = 0; i < 24; i++) {
                    for (j = 0; j < MB_MAX_PLAYERS; j++) {
                        if (happeningPlayers[j] != 0) {
                            func_80060034_60C34(j, i + 5);
                        }
                    }
                    HuPrcVSleep();
                }
                for (i = 0; i < MB_MAX_PLAYERS; i++) {
                    if (func_800600C0_60CC0(i) != spaceTypes[i]) {
                        func_80060034_60C34(i, spaceTypes[i]);
                    }
                }
                *temp_s3 = 1;
                break;
            case 1:
                omDelPrcObj(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

Process *func_8004C00C_4CC0C(void) {
    Process *temp_v0;
    UnkSize10 *temp_v0_2;

    temp_v0 = omAddPrcObj(func_8004BE4C_4CA4C, 0, 0x2000, 0x40);
    temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(UnkSize10));
    temp_v0->user_data = temp_v0_2;
    temp_v0_2->unk_00 = 0xA;
    return temp_v0;
}

void func_8004C060_4CC60(omObjData *obj) {
    Vec pos;
    Vec2f screen;

    if (D_800DF708_E0308 != 0) {
        pos.x = gPlayers[obj->work[3]].player_obj->coords.x;
        pos.y = gPlayers[obj->work[3]].player_obj->coords.y + 30.0f;
        pos.z = gPlayers[obj->work[3]].player_obj->coords.z;
        func_800537F8_543F8(&pos, &screen);
    } else {
        screen.x = D_800CBDD0_CC9D0[obj->work[3]].x;
        screen.y = D_800CBDD0_CC9D0[obj->work[3]].y;
    }
    if (obj->work[0] < 30) {
        if (obj->rot.x > 0.0f) {
            obj->trans.y -= 0.5f;
        } else {
            obj->trans.y += 0.5f;
        }
        SprPosSet(D_800DF6E0_E02E0[obj->work[3]], 0, screen.x - 16.0f, screen.y + obj->trans.y);
    } else {
        func_8004C2C0_4CEC0(obj->work[3]);
        return;
    }
    obj->work[0]++;
}

void func_8004C248_4CE48(void) {
    s32 i, j;

    for (i = 0; i < UNK_SIZE; i++) {
        D_800DF6E0_E02E0[i] = -1;
        D_800DF6F8_E02F8[i] = 0;
        for (j = 0; j < UNK_SIZE2; j++) {
            D_800DF6E8_E02E8[i][j] = -1;
        }
    }
}

void func_8004C2C0_4CEC0(s32 arg0) {
    s32 i;

    if (D_800DF6E0_E02E0[arg0] != -1) {
        SprKill(D_800DF6E0_E02E0[arg0]);
        D_800DF6E0_E02E0[arg0] = -1;
    }
    if (D_800DF6F8_E02F8[arg0] != 0) {
        omDelObj(D_800DF6F8_E02F8[arg0]);
        D_800DF6F8_E02F8[arg0] = 0;
    }

    for (i = 0; i < UNK_SIZE2; i++) {
        if (D_800DF6E8_E02E8[arg0][i] != -1) {
            SprAnimKill(D_800DF6E8_E02E8[arg0][i]);
            D_800DF6E8_E02E8[arg0][i] = -1;
        }
    }
}

void func_8004C394_4CF94(void) {
    s32 i;

    for (i = 0; i < UNK_SIZE; i++) {
        func_8004C2C0_4CEC0(i);
    }
}

void func_8004C3CC_4CFCC(s32 playerNo, s32 coins) {
    Vec pos;
    Vec2f screen;
    void *data;
    s16 group;
    s32 member = 0;

    if (D_800DF6E0_E02E0[playerNo] != -1) {
        return;
    }
    if (coins < -999) {
        coins = -999;
    }
    if (coins > 999) {
        coins = 999;
    }
    pos.x = gPlayers[playerNo].player_obj->coords.x;
    pos.y = gPlayers[playerNo].player_obj->coords.y + 30.0f;
    pos.z = gPlayers[playerNo].player_obj->coords.z;
    func_800537F8_543F8(&pos, &screen);
    D_800DF6F8_E02F8[playerNo] = omAddObj(-0x8000, 0, 0, -1, func_8004C060_4CC60);
    D_800DF6F8_E02F8[playerNo]->work[0] = 0;
    D_800DF6F8_E02F8[playerNo]->rot.x = coins;
    D_800DF6F8_E02F8[playerNo]->trans.x = screen.x - 16.0f;
    D_800DF6F8_E02F8[playerNo]->trans.y = 0.0f;
    D_800DF6F8_E02F8[playerNo]->work[3] = playerNo;
    D_800DF6E0_E02E0[playerNo] = group = SprCreate(5, 5);
    data = DataRead(0xA0010);
    D_800DF6E8_E02E8[playerNo][0] = SprAnimRead(data);
    DataClose(data);
    if (coins > 0) {
        data = DataRead(0xA002B);
    } else {
        data = DataRead(0xA002C);
    }
    D_800DF6E8_E02E8[playerNo][1] = SprAnimRead(data);
    DataClose(data);
    SprAnimSet(group, member, D_800DF6E8_E02E8[playerNo][0], 0);
    SprPrioSet(group, member, 0x2010);
    SprAttrSet(group, member, 0x1000);
    if (D_800DF708_E0308 != 0) {
        SprPosSet(group, member, screen.x - 16.0f, screen.y);
    } else {
        SprPosSet(group, member, D_800CBDD0_CC9D0[playerNo].x, D_800CBDD0_CC9D0[playerNo].y);
    }
    SprScaleSet(group, member, 0.5f, 0.5f);
    member++;
    SprAnimSet(group, member, D_800DF6E8_E02E8[playerNo][1], 0);
    func_8008225C_82E5C(group, member, 1);
    if (coins > 0) {
        func_800822A8_82EA8(group, member, 10, 0);
    } else {
        func_800822A8_82EA8(group, member, 11, 0);
    }
    SprPrioSet(group, member, 0x2010);
    SprAttrSet(group, member, 0x1000);
    SprPosSet(group, member, 16, 0);
    member++;
    coins = ABS(coins);
    if (coins >= 100) {
        SprAnimSet(group, member, D_800DF6E8_E02E8[playerNo][1], 0);
        func_8008225C_82E5C(group, member, 1);
        func_800822A8_82EA8(group, member, coins / 100, 0);
        SprPrioSet(group, member, 0x2010);
        SprAttrSet(group, member, 0x1000);
        SprPosSet(group, member, 32, 0);
        member++;
    }
    if (coins >= 10) {
        SprAnimSet(group, member, D_800DF6E8_E02E8[playerNo][1], 0);
        func_8008225C_82E5C(group, member, 1);
        func_800822A8_82EA8(group, member, coins / 10 % 10, 0);
        SprPrioSet(group, member, 0x2010);
        SprAttrSet(group, member, 0x1000);
        SprPosSet(group, member, member * 16, 0);
        member++;
    }
    coins %= 10;
    SprAnimSet(group, member, D_800DF6E8_E02E8[playerNo][1], 0);
    func_8008225C_82E5C(group, member, 1);
    func_800822A8_82EA8(group, member, coins, 0);
    SprPrioSet(group, member, 0x2010);
    SprAttrSet(group, member, 0x1000);
    SprPosSet(group, member, member * 16, 0);
    for (member++; member < 5; member++) {
        SprAttrSet(group, member, 0x8000);
    }
}

void func_8004CA14_4D614(s32 arg0, s32 arg1) {
    D_800DF708_E0308 = 0;
    func_8004C3CC_4CFCC(arg0, arg1);
}

void func_8004CA34_4D634(s32 player, s32 coins) {
    D_800DF708_E0308 = 1;
    func_8004C3CC_4CFCC(player, coins);
}
