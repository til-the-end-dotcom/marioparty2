#include "common.h"
#include "game/data.h"
#include "game/malloc.h"
#include "game/hvq.h"
#include "game/board.h"

/* the settings of one quest battle */
typedef struct QuestGame {
    /* 0x00 */ s8 group;
    /* 0x01 */ s8 partnerGroup;
    /* 0x02 */ s8 variant;
    /* 0x03 */ s8 partnerDifficulty;
    /* 0x04 */ s8 difficulty;
    /* 0x05 */ s8 unk_05;
    /* 0x06 */ s16 unk_06[3];
} QuestGame;

typedef struct QuestWork {
    /* 0x00 */ s32 unk_00[12];
    /* 0x30 */ s16 unk_30[3];
} QuestWork;

extern s8 D_800FD8A9_FE4A9[];
extern QuestWork *D_800FC88C_FD48C[];
extern u8 D_800FA656;
extern s16 D_80114F60_3BE100_name_5F;
extern s16 D_80114F72_3BE112_name_5F;
extern s8 D_80114250_3BD3F0_name_5F[];
extern QuestGame D_8011429C_3BD43C_name_5F[];
extern QuestGame D_80114338_3BD4D8_name_5F[];
extern QuestGame D_801144A0_3BD640_name_5F[];

void func_80113070_3BC210_name_5F(s16 game) {
    s16 characters[4];
    QuestGame *quest;
    QuestWork *work;
    s16 questNo;
    s16 character;
    s16 partner;
    s16 count;
    s16 i;
    s16 temp;
    s16 index;
    s16 a;
    s16 b;

    if (_CheckFlag(14)) {
        game = 72;
    }
    questNo = D_80114250_3BD3F0_name_5F[game];
    if (questNo == -1) {
        osSyncPrintf("instquest.c : qgameno error\n");
        while (TRUE) {
        }
    }
    partner = D_800FD8A9_FE4A9[0];
    character = D_800FD8A9_FE4A9[-1];
    switch (D_800FD8A9_FE4A9[3]) {
        case 0:
            quest = &D_8011429C_3BD43C_name_5F[questNo];
            break;
        case 1:
            quest = &D_80114338_3BD4D8_name_5F[questNo];
            break;
        default:
            quest = &D_801144A0_3BD640_name_5F[questNo];
            break;
    }
    work = D_800FC88C_FD48C[1];
    work->unk_30[0] = quest->unk_06[0];
    work->unk_30[1] = quest->unk_06[1];
    work->unk_30[2] = quest->unk_06[2];
    D_800FA656 = quest->variant;
    gPlayers[0].character = character;
    gPlayers[0].group = quest->group;
    if (_CheckFlag(14) == 0) {
        for (i = 0; i < MAX_PLAYERS; i++) {
            gPlayers[i].cpu_difficulty = quest->difficulty;
        }
    }
    count = 0;
    for (i = 0; i < 6; i++) {
        if (i == character || i == partner) {
            continue;
        }
        characters[count++] = i;
    }
    for (i = 0; i < 20; i++) {
        a = rand8() % 4;
        b = rand8() % 4;
        temp = characters[a];
        characters[a] = characters[b];
        characters[b] = temp;
    }
    for (i = 1; i < MAX_PLAYERS; i++) {
        gPlayers[i].flags |= 1;
    }
    if (quest->partnerGroup == -1) {
        switch (D_80114F60_3BE100_name_5F) {
            case 2:
                if (quest->group != 0) {
                    gPlayers[1].group = 1;
                    gPlayers[2].group = gPlayers[3].group = 0;
                } else {
                    gPlayers[1].group = 0;
                    gPlayers[2].group = gPlayers[3].group = 1;
                }
                break;
            case 1:
                if (quest->group == 0) {
                    gPlayers[1].group = gPlayers[2].group = gPlayers[3].group = 1;
                } else {
                    gPlayers[1].group = 0;
                    gPlayers[2].group = gPlayers[3].group = 1;
                }
                break;
            default:
                for (i = 1; i < MAX_PLAYERS; i++) {
                    gPlayers[i].group = i;
                }
                break;
        }
        for (i = 1; i < MAX_PLAYERS; i++) {
            gPlayers[i].character = characters[i];
        }
        return;
    }
    gPlayers[1].cpu_difficulty = quest->partnerDifficulty;
    gPlayers[1].character = partner;
    switch (D_80114F60_3BE100_name_5F) {
        case 2:
            index = questNo - 7;
            switch (index) {
                case 0:
                    gPlayers[0].group = 0;
                    gPlayers[1].group = 1;
                    gPlayers[2].group = 2;
                    gPlayers[3].group = 3;
                    break;
                case 14:
                    gPlayers[0].group = 0;
                    gPlayers[1].group = 1;
                    gPlayers[2].group = 2;
                    gPlayers[3].group = 3;
                    break;
                case 1:
                case 15:
                    gPlayers[0].group = 1;
                    gPlayers[1].group = 0;
                    gPlayers[2].group = 2;
                    gPlayers[3].group = 3;
                    break;
                case 16:
                    if (rand8() & 1) {
                        gPlayers[0].group = 0;
                        gPlayers[1].group = 1;
                    } else {
                        gPlayers[0].group = 1;
                        gPlayers[1].group = 0;
                    }
                    gPlayers[2].group = 2;
                    gPlayers[3].group = 3;
                    break;
                default:
                    if (quest->group == 0) {
                        gPlayers[1].group = quest->partnerGroup;
                        gPlayers[2].group = gPlayers[3].group = 1;
                    } else {
                        gPlayers[1].group = quest->partnerGroup;
                        gPlayers[2].group = gPlayers[3].group = 0;
                    }
                    break;
            }
            break;
        case 1:
            if (quest->group == 0) {
                gPlayers[1].group = gPlayers[2].group = gPlayers[3].group = 1;
            } else {
                gPlayers[2].group = 0;
                gPlayers[0].group = gPlayers[1].group = gPlayers[3].group = 1;
                gPlayers[1].cpu_difficulty = gPlayers[3].cpu_difficulty = quest->partnerDifficulty;
            }
            break;
        default:
            for (i = 1; i < MAX_PLAYERS; i++) {
                gPlayers[i].group = i;
            }
            break;
    }
    for (i = 2; i < MAX_PLAYERS; i++) {
        gPlayers[i].character = characters[i];
    }
}

void func_801136C4_3BC864_name_5F(s16 game) {
    D_80114F60_3BE100_name_5F = D_80114F72_3BE112_name_5F;
    func_80113070_3BC210_name_5F(game);
}
