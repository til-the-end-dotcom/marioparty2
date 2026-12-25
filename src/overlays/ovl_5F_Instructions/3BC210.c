/*
 * The minigames of the Mini-Game Coaster: level of the computer players, group, variant and task of each game come
 * from a table for the course (Easy, Normal, Hard). The names in the source print were "instquest.c".
 * Overlays 5F and 60 have the same code.
 */
#include "common.h"
#include "game/data.h"
#include "game/malloc.h"
#include "game/hvq.h"
#include "game/board.h"
#include "game/save.h"
#include "game/coaster.h"
#include "game/sysflag.h"
#include "game/mgno.h"
#include "game/gamework_data.h"
#include "game/instplayer.h"

/* the settings of one minigame of the coaster */
typedef struct QuestGame {
    /* 0x00 */ s8 group;
    /* 0x01 */ s8 partnerGroup;
    /* 0x02 */ s8 variant;
    /* 0x03 */ s8 partnerDifficulty;
    /* 0x04 */ s8 difficulty;
    /* 0x05 */ s8 unk_05;
    /* 0x06 */ s16 mess[3]; // numbers of the three messages
} QuestGame;

extern s16 inst_QuestType; // type of the minigame in the demo
extern s16 inst_DemoType; // type of the minigame
extern s8 inst_QuestNoTbl[]; // row of these for each minigame and the last game, or -1
extern QuestGame inst_QuestEasyTbl[]; // the tasks of the coaster, Easy
extern QuestGame inst_QuestNormalTbl[]; // the same, Normal
extern QuestGame inst_QuestHardTbl[]; // the same, Hard

// Sets group, character and level of the players, the variant and the messages for a minigame of the coaster.
void inst_QuestInit(s16 game) {
    s16 characters[4];
    QuestGame *quest;
    InstWork *work;
    s16 questNo;
    s16 character;
    s16 partner;
    s16 count;
    s16 i;
    s16 temp;
    s16 index;
    s16 a;
    s16 b;

    if (_CheckFlag(FLAG_COASTER_LAST_GAME)) {
        game = 72;
    }
    questNo = inst_QuestNoTbl[game];
    if (questNo == -1) {
        osSyncPrintf("instquest.c : qgameno error\n");
        while (TRUE) {
        }
    }
    partner = coasterWork.character[1];
    character = coasterWork.character[0];
    switch (coasterWork.difficulty) {
        case 0:
            quest = &inst_QuestEasyTbl[questNo];
            break;
        case 1:
            quest = &inst_QuestNormalTbl[questNo];
            break;
        default:
            quest = &inst_QuestHardTbl[questNo];
            break;
    }
    work = instWork;
    work->questMess[0] = quest->mess[0];
    work->questMess[1] = quest->mess[1];
    work->questMess[2] = quest->mess[2];
    mgVariantNo = quest->variant;
    gPlayers[0].character = character;
    gPlayers[0].group = quest->group;
    if (_CheckFlag(FLAG_COASTER_LAST_GAME) == 0) {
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
        gPlayers[i].flags |= PLAYER_IS_CPU;
    }
    if (quest->partnerGroup == -1) {
        switch (inst_QuestType) {
            case MG_TYPE_2VS2:
                if (quest->group != 0) {
                    gPlayers[1].group = 1;
                    gPlayers[2].group = gPlayers[3].group = 0;
                } else {
                    gPlayers[1].group = 0;
                    gPlayers[2].group = gPlayers[3].group = 1;
                }
                break;
            case MG_TYPE_1VS3:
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
    switch (inst_QuestType) {
        case MG_TYPE_2VS2:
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
        case MG_TYPE_1VS3:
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

// The same, with the type of the minigame.
void inst_QuestSetup(s16 game) {
    inst_QuestType = inst_DemoType;
    inst_QuestInit(game);
}
