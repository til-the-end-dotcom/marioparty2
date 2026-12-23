#include "common.h"
#include "game/board.h"
#include "types.h"
#include "game/gamework_data.h"

void func_800506A0_512A0(omObjData *obj);
void func_80023DAC_249AC(s16 arg0, char *name1, s16 arg2, char *name2);

extern omObjData *D_800CC1F4_CCDF4;
extern s16 D_800DF9A0_E05A0;
extern Object *D_800F64C8_F70C8;
extern s32 D_800CC0F0_CCCF0[];
extern char *D_800CC110_CCD10[];
extern u8 D_800CC128_CCD28[];
extern s32 *D_800CC1D8_CCDD8[];

void func_800506A0_512A0(omObjData *obj) {
    GW_PLAYER *player = BoardPlayerGet(obj->work[0]);

    func_800B3170_B3D70(&D_800CC1F0_CCDF0->coords, &player->player_obj->coords);
    func_800B3170_B3D70(&D_800CC1F0_CCDF0->rot, &player->player_obj->rot);
    D_800CC1F0_CCDF0->velocity.x = player->player_obj->velocity.x;
}

INCLUDE_RODATA("asm/nonmatchings/512A0", D_800D2D38_D3938);

INCLUDE_RODATA("asm/nonmatchings/512A0", D_800D2D4C_D394C);

INCLUDE_RODATA("asm/nonmatchings/512A0", D_800D2D5C_D395C);

INCLUDE_RODATA("asm/nonmatchings/512A0", D_800D2D6C_D396C);

INCLUDE_RODATA("asm/nonmatchings/512A0", D_800D2D84_D3984);

INCLUDE_RODATA("asm/nonmatchings/512A0", D_800D2D98_D3998);

Object *func_8005070C_5130C(void) {
    u32 playerNo = GwSystem.current_player_index;
    GW_PLAYER *player = BoardPlayerGet(CUR_PLAYER);
    Object *model;
    omObjData *obj;

    func_80050860_51460();
    if (playerNo < 4) {
        D_800CC1F0_CCDF0 = func_80043510_44110(0x70, D_800CC0F0_CCCF0);
        obj = omAddObj(0x3FFF, 0, 0, -1, func_800506A0_512A0);
        D_800CC1F4_CCDF4 = obj;
        obj->work[0] = playerNo;
        func_80023DAC_249AC(player->player_obj->omObj1->model[0], D_800CC110_CCD10[gPlayers[playerNo].character], D_800CC1F0_CCDF0->omObj1->model[0], "21_kimoti_1b-atama_3");
        func_800B3170_B3D70(&D_800CC1F0_CCDF0->coords, &player->player_obj->coords);
    } else {
        model = func_80043510_44110(D_800CC128_CCD28[GwSystem.current_board_index], D_800CC1D8_CCDD8[GwSystem.current_board_index]);
        D_800CC1F0_CCDF0 = model;
        gPlayers[4].player_obj = model;
        func_800442DC_44EDC(model);
    }
    return D_800CC1F0_CCDF0;
}

void func_80050860_51460(void) {
    if (D_800CC1F0_CCDF0 != NULL) {
        func_8004430C_44F0C(D_800CC1F0_CCDF0);
        D_800CC1F0_CCDF0 = NULL;
    }
    if (D_800CC1F4_CCDF4 != NULL) {
        omDelObj(D_800CC1F4_CCDF4);
        D_800CC1F4_CCDF4 = NULL;
    }
}

void func_800508B4_514B4(void) {
    D_800CC1F0_CCDF0 = NULL;
    D_800CC1F4_CCDF4 = NULL;
}

void func_800508C8_514C8(void) {
    func_80050860_51460();
}

void func_800508E4_514E4(s16 arg0, s32 arg1) {
    func_80044494_45094(D_800CC1F0_CCDF0, arg0, arg1);
}

void func_80050910_51510(s16 arg0, s16 arg1, s16 arg2, s32 arg3) {
    func_80044530_45130(D_800CC1F0_CCDF0, arg0, arg1, arg2, arg3);
}

void func_80050950_51550(void) {
    func_800B3170_B3D70(&D_800CC1F0_CCDF0->coords, &D_800F64C8_F70C8->coords);
    func_80054C78_55878(D_800DF9A0_E05A0, &gPlayers[4].cur_chain_index, &gPlayers[4].cur_chain_index + 1);
    func_80054C78_55878(D_800DF9A0_E05A0, &gPlayers[4].next_chain_index, &gPlayers[4].next_chain_index + 1);
    gPlayers[4].next_space_index = gPlayers[4].next_space_index + 1;
}

void func_800509C4_515C4(s16 arg0) {
    D_800DF9A0_E05A0 = arg0;
}

void func_800509D0_515D0(void) {
    if (D_800CC1F0_CCDF0 != NULL) {
        func_800442DC_44EDC(D_800CC1F0_CCDF0);
    }
}

void func_800509FC_515FC(void) {
    if (D_800CC1F0_CCDF0 != NULL) {
        func_80044258_44E58(D_800CC1F0_CCDF0);
    }
}
