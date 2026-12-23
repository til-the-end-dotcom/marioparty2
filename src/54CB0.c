#include "common.h"
#include "game/board.h"
#include "enums.h"

void func_800541C0_54DC0(void);
void func_800540B0_54CB0(s16 arg0);
f32 func_80051810_52410(void);
void func_800542FC_54EFC(Gfx **dl, Mtx *arg1, u8 camIndex);
void func_800553EC_55FEC(void);
void func_800554EC_560EC(void);
s16 func_800558F4_564F4(void);
void func_800558E8_564E8(s16 arg0);

extern u16 D_800E18D0_E24D0; //total current board spaces
extern u8 D_800CC570_CD170[];
extern s16 D_800E1B66_E2766;
extern s16 D_800E1B88_E2788; //total blue spaces hidden blocks cannot spawn on
extern s16 D_800E1B68_E2768[];
extern s16 D_800E1968_E2568[];
extern s32 D_800E1960_E2560;
extern f32 D_800E1940_E2540[];
extern s16 D_800E1B8A_E278A[];
extern void* D_800CC280_CCE80;
extern void* D_800E192C_E252C;
extern void* D_800E1930_E2530;
extern void* D_800E1934_E2534;
extern void* D_800E1938_E2538;
extern u16 D_800E18D2_E24D2;
extern SpaceData* D_800E18D4_E24D4;
extern LinkData* D_800E18D8_E24D8;
extern u16 D_800FCE90_FDA90;
extern s32 D_800E193C_E253C;
extern u8* D_800E18E0_E24E0[18];
extern s16 D_800E1928_E2528;
extern s32 D_800CC284_CCE84[18];
extern s32 D_800CC2CC_CCECC[18];
extern s32 D_800CC314_CCF14[18];
extern s32 D_800CC350_CCF50[18];
extern s32 D_800CC398_CCF98[18];

extern s16 D_800F8D12_F9912;

#include "game/camera.h"

extern Gfx D_800CC4E0_CD0E0[];
extern Vtx D_000CC460[];
extern Vtx D_000CC4A0[];
extern f32 D_800CC3E0_CCFE0[];
extern f32 D_800CC428_CD028[];
extern s16 D_800F928C_F9E8C;
extern Mtx *D_800FD83C_FE43C;
void func_80025830_26430(Mtx *, f32, f32, f32);
void func_80053754_54354(Vec2f *);
void func_800B30D0_B3CD0(Mtx *, Mtx *);

void func_800540B0_54CB0(s16 arg0) {
    s32 *files;
    s32 i;

    D_800E1928_E2528 = arg0;
    switch (arg0) {
        case 0:
            files = D_800CC284_CCE84;
            break;
        case 1:
            files = D_800CC2CC_CCECC;
            break;
        default:
            files = D_800CC314_CCF14;
            break;
        case 3:
            files = D_800CC350_CCF50;
            break;
        case 4:
            files = D_800CC398_CCF98;
            break;
    }
    for (i = 0; i < ARRAY_COUNT(D_800E18E0_E24E0); i++) {
        if (files[i] != 0) {
            D_800E18E0_E24E0[i] = DataRead(files[i]);
        } else {
            D_800E18E0_E24E0[i] = NULL;
        }
    }
}

void func_800541C0_54DC0(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_800E18E0_E24E0); i++) {
        if (D_800E18E0_E24E0[i] != 0) {
            DataClose(D_800E18E0_E24E0[i]);
        }
        D_800E18E0_E24E0[i] = 0;
    }
}

void func_80054228_54E28(void) {
    if (D_800F8D12_F9912 != 0) {
        func_800540B0_54CB0(3);
    } else {
        func_800540B0_54CB0(0);
    }
    D_800CC280_CCE80 = NULL;
    D_800E1960_E2560 = 0;
}

void func_80054268_54E68(f32 arg0) {
    if (D_800E1960_E2560 != 8) {
        D_800E1940_E2540[D_800E1960_E2560++] = arg0;
    }
}

void func_8005429C_54E9C(void) {
    func_800541C0_54DC0();
}

void func_800542B8_54EB8(s16 arg0) {
    func_800541C0_54DC0();
    func_800540B0_54CB0(arg0);
}

void func_800542E8_54EE8(s32 arg0, s16 arg1) {
    D_800E1B8A_E278A[arg0] = arg1;
}

void func_800542FC_54EFC(Gfx **dl, Mtx *arg1, u8 camIndex) {
    GW_SYSTEM *system = &GwSystem;
    Mtx mtx;
    Vec2f vec;
    Vtx *vtx;
    f32 *scales;
    f32 scale;
    SpaceData *space;
    Mtx *out;
    s32 markerNo = 0;
    s32 type;
    s32 j;
    u16 count;
    s16 size;

    if (camIndex == 0 && D_800FCE90_FDA90 != 0) {
        gSPDisplayList((*dl)++, D_800CC4E0_CD0E0);
        func_800204C0_210C0(0, dl);
        func_8002064C_2124C(0, dl);
        func_80053754_54354(&vec);
        switch (D_800E1928_E2528) {
            case 0:
            case 3:
                size = 32;
                vtx = D_000CC460;
                scales = D_800CC3E0_CCFE0;
                break;
            case 1:
            case 4:
                size = 8;
                vtx = D_000CC4A0;
                scales = D_800CC3E0_CCFE0;
                break;
            default:
                size = 32;
                vtx = D_000CC460;
                scales = D_800CC428_CD028;
                break;
        }
        for (type = 0; type < 18; type++) {
            if (D_800E18E0_E24E0[type] == NULL) {
                continue;
            }
            scale = scales[type];
            gDPLoadTextureBlock((*dl)++, D_800E18E0_E24E0[type] + 0x10, G_IM_FMT_RGBA, G_IM_SIZ_32b, size, size, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK,
                                G_TX_NOLOD, G_TX_NOLOD);
            space = NULL;
            if (type == 16) {
                if (_CheckFlag(0xD) || _CheckFlag(0xC)) {
                    continue;
                }
                if (system->current_board_index != 8) {
                    space = GetSpaceData(D_800E1B8A_E278A[system->star_spawn_indices[system->unk_0A]]);
                }
            } else if (type == 17) {
                if (_CheckFlag(0xD) || _CheckFlag(0xC)) {
                    continue;
                }
                if (system->unk_1C != -1 && system->current_board_index != 8) {
                    space = GetSpaceData(D_800E1B8A_E278A[system->unk_1C]);
                }
            }
            for (j = 0; j < (count = D_800E18D0_E24D0); j++) {
                if (j == 0 && space != NULL) {
                    j = count;
                } else {
                    space = GetSpaceData(j);
                    if (space->space_type != type) {
                        continue;
                    }
                    if (!(space->unk_00 & 1)) {
                        continue;
                    }
                }
                func_800B30D0_B3CD0(&mtx, arg1 + 1);
                func_80025770_26370(&mtx, space->coords.x, space->coords.y, space->coords.z);
                if (type == 13 && markerNo < D_800E1960_E2560) {
                    func_80026104_26D04(&mtx, D_800E1940_E2540[markerNo++]);
                }
                func_80025830_26430(&mtx, scale * space->rot.x, 1.0f, scale * space->rot.z);
                out = &D_800FD83C_FE43C[D_800F928C_F9E8C++];
                func_800B3040_B3C40(&mtx, out);
                gSPMatrix((*dl)++, OS_K0_TO_PHYSICAL(out), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPVertex((*dl)++, vtx, 4, 0);
                gSP1Quadrangle((*dl)++, 0, 1, 2, 3, 0);
            }
        }
    }
}

u16 *func_8005484C_5544C(u16 *base, s32 offset) {
    return (u16 *)((u8 *)base + *(u16 *)((u8 *)base + offset));
}

s32 func_8005485C_5545C(s32 arg0, s32 arg1) {
    f32 sp10[3];
    LinkData* var_s1_2;
    SpaceData* var_s1;
    s16* temp_v0_3;
    u16* var_s0_2;
    s32 var_s2;
    s32 var_v1;
    u16* temp_s3;
    u16* temp_v0_2;
    struct var_s0* var_s0;

    D_800CC280_CCE80 = DataRead((arg0 << 0x10) | (arg1 << 0x10 >> 0x10));
    if (D_800CC280_CCE80 != NULL) {
        D_800E192C_E252C = 0;
        D_800E1930_E2530 = 0;
        D_800E1934_E2534 = 0;
        D_800E1938_E2538 = 0;
        var_s0_2 = D_800CC280_CCE80;
        D_800E18D0_E24D0 = var_s0_2[0];
        D_800E18D2_E24D2 = var_s0_2[1];
        D_800E18D4_E24D4 = HuMemMemoryAllocTemp(D_800E18D0_E24D0 * 0x24);
        var_s0_2 = func_8005484C_5544C(D_800CC280_CCE80, 4);
        var_s1 = D_800E18D4_E24D4;
        for (var_s2 = 0; var_s2 < D_800E18D0_E24D0; var_s2++) {
            var_s1->unk_00 = 1;
            var_s1->unk_02 = *var_s0_2++;
            var_s1->space_type = *var_s0_2++;
            sp10[0] = var_s1->coords.x = (((f32*)var_s0_2))[0] * 5.0f * func_80051810_52410();
            sp10[1] = var_s1->coords.y = (((f32*)var_s0_2))[1] * 5.0f * func_80051810_52410();
            sp10[2] = var_s1->coords.z = (((f32*)var_s0_2))[2] * 5.0f * func_80051810_52410();
            var_s0_2 += 6;
            var_s1->rot.x = func_80051810_52410();
            var_s1->rot.y = func_80051810_52410();
            var_s1->rot.z = func_80051810_52410();
            var_s1->event_list = NULL;
            var_s1 += 1;
        }
        (void)sp10; // Suppress unused variable warning
        D_800E18D8_E24D8 = HuMemMemoryAllocTemp(D_800E18D2_E24D2 * 8);
        temp_s3 = func_8005484C_5544C(D_800CC280_CCE80, 6);
        var_s1_2 = D_800E18D8_E24D8;
        for (var_s2 = 0; var_s2 < D_800E18D2_E24D2; var_s2++) {
            var_s0_2 = func_8005484C_5544C(temp_s3, var_s2 * 2);
            var_s1_2->chainIndicies = *var_s0_2++;
            var_s1_2->spaces = HuMemMemoryAllocTemp(((var_s1_2->chainIndicies << 1)));
            temp_v0_3 = var_s1_2->spaces;
            for (var_v1 = 0; var_v1 < var_s1_2->chainIndicies; var_v1++) {
                *temp_v0_3++ = *var_s0_2++;
            }
            var_s1_2 += 1;
        }
        DataClose(D_800CC280_CCE80);
        func_8002D018_2DC18(1, &func_800542FC_54EFC);
        D_800FCE90_FDA90 = 1;
    }
    D_800E1B66_E2766 = 0;
    D_800E1B88_E2788 = 0;

    return 0;
}

void func_80054AE8_556E8(void) {
    LinkData *link;
    s32 i;

    if (D_800CC280_CCE80 != NULL) {
        D_800CC280_CCE80 = NULL;
        D_800FCE90_FDA90 = 0;
        HuMemMemoryFreeTemp(D_800E18D4_E24D4);
        link = D_800E18D8_E24D8;
        for (i = 0; i < D_800E18D2_E24D2; i++, link++) {
            HuMemMemoryFreeTemp(link->spaces);
        }
        HuMemMemoryFreeTemp(D_800E18D8_E24D8);
        func_8002D018_2DC18(1, NULL);
    }
}

SpaceData *GetSpaceData(s16 arg0) {
    return &D_800E18D4_E24D4[arg0];
}

s16 func_80054BB0_557B0(u16 linkIdx, u16 spaceIdx) {
    return D_800E18D8_E24D8[linkIdx].spaces[spaceIdx];
}

s16 func_80054BDC_557DC(u16 arg0) {
    return D_800E18D8_E24D8[arg0].chainIndicies;
}

s16 func_80054BF8_557F8(s16 arg0, s16 arg1) {
    s32 i;

    for (i = 0; i < func_80054BDC_557DC(arg1); i++) {
        if (func_80054BB0_557B0(arg1, i) == arg0) {
            return i;
        }
    }
    return -1;
}

void func_80054C78_55878(s16 spaceIdx, s16 *link, s16 *index) {
    s32 i;
    s32 j;

    for (i = 0; i < D_800E18D2_E24D2; i++) {
        for (j = 0; j < func_80054BDC_557DC(i); j++) {
            if (func_80054BB0_557B0(i, j) == spaceIdx) {
                *link = i;
                *index = j;
                return;
            }
        }
    }
}

s32 func_80054D3C_5593C(s16 arg0, s16 *arg1, s16 *arg2) {
    s16 link;
    s32 i;

    for (i = 0; i < D_800E18D2_E24D2; i++) {
        if (*arg1 == i) {
            continue;
        }
        link = func_80054BF8_557F8(arg0, i);
        if (link != -1) {
            *arg1 = i;
            *arg2 = link;
            return 0;
        }
    }
    return -1;
}

void func_80054DEC_559EC(void) {
    LinkData *chain;
    s16 *space;
    s16 i;
    s16 j;
    s16 k;

    chain = D_800E18D8_E24D8;

    for (i = 0; i < D_800E18D2_E24D2; i++) {
        space = chain->spaces;

        for (j = 0; j < chain->chainIndicies; j++) {
            if (GetSpaceData(*space)->space_type == 0) {
                for (k = 0; k < 4; k++) {
                    func_800572E0_57EE0(k, i, j);
                }
                return;
            }
            space++;
        }
        chain++;
    }

    for (k = 0; k < 4; k++) {
        func_800572E0_57EE0(k, 0, 0);
    }
}

s16 func_80054F1C_55B1C(u16 arg0, u16 arg1) {
    s32 linkNum;
    s32 i;
    u8 count;

    linkNum = func_80054BDC_557DC(arg1);
    count = (rand8() % 30) + 1;
    
    for (i = 0;;) {
        if (D_800CC570_CD170[GetSpaceData(func_80054BB0_557B0(arg1, i))->space_type & 0xF] & arg0) {
            if (--count == 0) {
                break;
            }
        }
        
        i++;
        if (i>= linkNum) {
            i = 0;
        }
    }
    return i;
}

s16 func_80055008_55C08(u16 arg0, u8 arg1) {
    u8 var_s1;
    SpaceData* space;
    s32 i, j;
    var_s1 = 0;

    for (i = 0; i < D_800E18D0_E24D0; i++) {
        space = GetSpaceData(i);
        if (D_800CC570_CD170[space->space_type & 0xF] & arg0) {
            var_s1++;
        }
    }

    var_s1 -= D_800E1B88_E2788;
    if (arg1 < 5) {
        var_s1 -= D_800E1B66_E2766;
    }

    var_s1 = func_8005A358_5AF58(var_s1);

    for (i = 0;; i = (++i < D_800E18D0_E24D0) ? i : 0) {
        space = GetSpaceData(i);
        for (j = 0; j < D_800E1B88_E2788; j++) {
            if (D_800E1B68_E2768[j] == i) {
                break;
            }
        }

        if (j == D_800E1B88_E2788) {
            if (arg1 < 5) {
                for (j = 0; j < D_800E1B66_E2766; j++) {
                    if (D_800E1968_E2568[j] == i) {
                        break;
                    }
                }

                if (j == D_800E1B66_E2766) {
                    if (D_800CC570_CD170[space->space_type & 0xF] & arg0) {
                        if (var_s1 == 0) {
                            break;
                        }
                        var_s1--;
                    }
                }
            } else {
                if (D_800CC570_CD170[space->space_type & 0xF] & arg0) {
                    if (var_s1 == 0) {
                        break;
                    }
                    var_s1--;
                }
            }
        }
    }
    return i;
}


void func_8005521C_55E1C(s16 spaceIdx, s32 newSpaceType) {
    GetSpaceData(spaceIdx)->space_type = newSpaceType;
}

void func_8005524C_55E4C(u16 linkNo, u16 curSpaceType, u8 newSpaceType) {
    s32 linkSpaceCount;
    SpaceData *space;
    s32 i;

    linkSpaceCount = func_80054BDC_557DC(linkNo);

    for (i = 0; i < linkSpaceCount; i++) {
        space = GetSpaceData(func_80054BB0_557B0(linkNo, i));
        if (space->space_type == curSpaceType) {
            space->space_type = newSpaceType;
        }
    }
}

void func_800552E8_55EE8(void) {
    SpaceData* temp_v0;
    f32 temp_f22;
    f32 var_f20;
    Process* proc =  HuPrcCurrentGet();

    temp_v0 = GetSpaceData((s16)(s32)proc->user_data);
    temp_f22 = temp_v0->rot.x;
    var_f20 = temp_f22 + 0.03f;
    if (D_800CC280_CCE80 != 0) {
        while (1) {
            HuPrcVSleep();
            
            var_f20 -= 0.005f;
            if (var_f20 <= temp_f22) {
                var_f20 = temp_f22;
            }
            
            temp_v0->rot.x = var_f20;
            temp_v0->rot.z = var_f20;
            if ((var_f20 <= temp_f22) || (D_800CC280_CCE80 == 0)) {
                break;
            }            
        }

    }
    omDelPrcObj(NULL);
}

void func_800553A8_55FA8(s16 arg0) {
    omAddPrcObj(func_800552E8_55EE8, 0xEF00, 0, 0)->user_data = (void *)(s32)arg0;
}

void func_800553EC_55FEC(void) {
    Process *process = HuPrcCurrentGet();
    SpaceData *space = GetSpaceData((s16)(s32)process->user_data);
    f32 scale = 1.0f;

    if (D_800CC280_CCE80 != NULL) {
        while (1) {
            HuPrcVSleep();
            scale -= 0.1f;
            if (scale <= 0.0f) {
                scale = 0.0f;
            }
            space->rot.x = scale;
            space->rot.z = scale;
            if (scale <= 0.0f || D_800CC280_CCE80 == NULL) {
                break;
            }
        }
    }
    omDelPrcObj(NULL);
}

void func_800554A8_560A8(s16 arg0) {
    omAddPrcObj(func_800553EC_55FEC, 0xEF00, 0, 0)->user_data = (void *)(s32)arg0;
}

void func_800554EC_560EC(void) {
    Process *process = HuPrcCurrentGet();
    SpaceData *space = GetSpaceData((s16)(s32)process->user_data);
    f32 scale = 0.0f;

    if (D_800CC280_CCE80 != NULL) {
        while (1) {
            HuPrcVSleep();
            scale += 0.1f;
            if (scale >= 1.0f) {
                scale = 1.0f;
            }
            space->rot.x = scale;
            space->rot.z = scale;
            if (scale >= 1.0f || D_800CC280_CCE80 == NULL) {
                break;
            }
        }
    }
    omDelPrcObj(NULL);
}

void func_800555A8_561A8(s16 arg0) {
    omAddPrcObj(func_800554EC_560EC, 0xEF00, 0, 0)->user_data = (void *)(s32)arg0;
}

void func_800555EC_561EC(s16 arg0, void *arg1) {
    switch (arg0) {
        case -2:
            D_800E192C_E252C = arg1;
            break;
        case -3:
            D_800E1930_E2530 = arg1;
            break;
        case -4:
            D_800E1934_E2534 = arg1;
            break;
        case -5:
            D_800E1938_E2538 = arg1;
            break;
        default:
            GetSpaceData(arg0)->event_list = arg1;
            break;
    }
}

void func_8005568C_5628C(event_table_entry *arg0) {
    event_table_entry *entry;

    for (entry = arg0; entry->space_index != -1; entry++) {
        func_800555EC_561EC(entry->space_index, entry->event_list);
    }
}

s32 func_800556F4_562F4(s16 arg0, s16 arg1) {
    event_list_entry *entry;
    Process *proc;
    s16 prevSpace;
    s32 ret;

    if ((GwSystem.current_player_index == 4) && (arg1 != 1)) {
        return 0;
    }

    switch (arg0) {
        case -2: entry = D_800E192C_E252C; break;
        case -3: entry = D_800E1930_E2530; break;
        case -4: entry = D_800E1934_E2534; break;
        case -5: entry = D_800E1938_E2538; break;
        default: entry = GetSpaceData(arg0)->event_list;     break;
    }

    ret = 0;
    prevSpace = func_800558F4_564F4();
    func_800558E8_564E8(arg0);

    if (entry != NULL) {
        while (entry->activation_type != 0) {
            if (entry->activation_type == arg1) {
                D_800E193C_E253C = 0;
                switch (entry->execution_type) {
                    case 1:
                        entry->event_fn();
                        break;
                    case 2:
                        proc = HuPrcCurrentGet();
                        HuPrcChildLink(proc, omAddPrcObj(entry->event_fn, 0x4800, 0, 0));
                        HuPrcChildWatch();
                        break;
                }
                ret |= D_800E193C_E253C;
            }
            entry++;
        }
    }

    func_800558E8_564E8(prevSpace);
    return ret;
}

void func_800558DC_564DC(s32 arg0) {
    D_800E193C_E253C = arg0;
}

void func_800558E8_564E8(s16 spaceIdx) {
    GwSystem.curPlayerAbsSpaceIndex = spaceIdx;
}

s16 func_800558F4_564F4(void) {
    return GwSystem.curPlayerAbsSpaceIndex;
}

s16 func_80055900_56500(u8 arg0) {
    return func_80055008_55C08(2, arg0);
}

void func_80055928_56528(s16 *arg0) {
    s32 i;

    for (i = 0; *arg0 != -1; i++) {
        D_800E1968_E2568[i] = *arg0++;
    }
    
    D_800E1B66_E2766 = i;
}

void func_80055980_56580(s16 *arg0) {
    s32 i;

    for (i = 0; *arg0 != -1; i++) {
        D_800E1B68_E2768[i] = *arg0++;
    }
    
    D_800E1B88_E2788 = i;
}
