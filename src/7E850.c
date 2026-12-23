#include "common.h"
#include "engine/siman.h"
#include "game/vibrator.h"

typedef struct ScTask {
    /* 0x00 */ OSTask list;
    /* 0x40 */ OSMesgQueue *msgQ;
    /* 0x44 */ OSMesg msg;
} ScTask;

extern OSMesgQueue D_800EB918_EC518;
extern OSMesg D_800EB930_EC530[];
extern SchedClient *D_800EB910_EC510;
extern OSMesgQueue D_800EB950_EC550;
extern ScTask *D_800ECAD0_ED6D0;
extern ScTask *D_800ECAD4_ED6D4;
extern s32 D_800ECAD8_ED6D8;
extern s32 D_800ECB00_ED700;
extern OSMesgQueue D_800ECB08_ED708;
extern OSMesgQueue D_800F8F40_F9B40;
extern OSMesgQueue D_800EB988_EC588;
extern OSMesgQueue D_800F8F68_F9B68;
extern void *D_800ECB50_ED750;
extern void *D_800ECBD0_ED7D0;

void func_8007E754_7F354(void);
void func_8007E8D4_7F4D4(void);
extern s16 func_8007C0BC_7CCBC(s32, s32, s32);
extern void func_8007C134_7CD34(s16);
extern void func_8007C254_7CE54(void);

extern s32 D_800F9290_F9E90;
enum {
    FGRP_CAMERA,
    FGRP_MINIGAME,
    FGRP_NUTS_1,
    FGRP_NUTS_2,
    FGRP_PLAYER_1,
    FGRP_PLAYER_2
};
void func_80075354_75F54(void);
extern u32 D_800FA6F8_FB2F8;
extern u32 D_800FA65C_FB25C;
extern s32 D_800FDC6C_FE86C;
extern OSViMode D_800CDF10_CEB10[];
extern OSMesg D_800EB968_EC568[];
extern OSMesg D_800EB9A0_EC5A0[];
extern OSMesg D_800ECAE0_ED6E0[];
extern OSMesg D_800ECB20_ED720[];
extern OSMesg D_800ECB28_ED728[];
#define SCHED_STACK_SIZE 0x80 // in u64

extern OSThread D_800EB9C0_EC5C0;
extern u64 D_800EBB70_EC770[SCHED_STACK_SIZE];
void func_8007E638_7F238(void);
extern OSThread D_800EBF70_ECB70;
extern u64 D_800EC120_ECD20[SCHED_STACK_SIZE];
extern s32 D_800CF0AC_CFCAC;
extern OSThread D_800EC520_ED120;
extern u64 D_800EC6D0_ED2D0[SCHED_STACK_SIZE];
extern u8 D_800EB900_EC500;
extern u8 D_800FD420_FE020[];

void func_8007E0F8_7ECF8(void *data);
extern void func_8007BEC4_7CAC4(void);
extern void func_800A7C80_A8880(void);

#include "game/gamework_data.h"

extern u8 D_800FD8A8_FE4A8[];
extern s8 D_800CCFBF_CDBBF;
extern s16 D_800CD590_CE190;
s32 func_8001AEDC_1BADC(void *);
s32 func_8001B078_1BC78(u16, void *, s16);
void func_8001CA48_1D648(void);
void func_80067D90_68990(void);
void func_8007DF98_7EB98(void);
void func_8007E180_7ED80(void);
void func_800461C8_46DC8(void);
void func_80075060_75C60(void);
void func_80075144_75D44(void);
void func_800751E0_75DE0(void);
void func_8007E0C8_7ECC8(void *data);

u16 func_8007DC50_7E850(void) {
    return GetSaveFileChecksum(0, (EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE) - 0x10);
}

u16 func_8007DC74_7E874(void) {
    u16 checksum = 0;

    if (D_800EB900_EC500 != 0) {
        func_8001B078_1BC78((EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE) - 0x10, &checksum, 2);
    }
    return checksum;
}

extern u8 D_800EB900_EC500;

void func_8007DCAC_7E8AC(void) {
    u16 checksumResult;

    checksumResult = func_8007DC50_7E850();
    if (D_800EB900_EC500 != 0) {
        func_8001AFD8_1BBD8((EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE) - 0x10, &checksumResult, 2);
    }
}

void func_8007DCE8_7E8E8(void) {
    func_80067D90_68990();
    func_8001CA48_1D648();
    D_800F8C60.unk_70 = 0;
    D_800F8C60.languageIndex = 2;
    func_8007DF98_7EB98();
    func_8007E180_7ED80();
    if (D_800EB900_EC500 != 0) {
        func_8001AFD8_1BBD8(0x1BC, D_800FD8A8_FE4A8, 0x12);
        func_8001AFD8_1BBD8(0x1CE, D_800FD420_FE020, 0x12);
        func_8007DCAC_7E8AC();
    }
}

s32 func_8007DD68_7E968(void) {
    s32 status;
    s32 i;
    s32 error;

    for (i = 0; i < 4; i++) {
        if (HuGetPadInserted(i) == 1) {
            break;
        }
    }
    if (i == 4) {
        D_800CCFBF_CDBBF = 1;
    }
    error = 0;
    if (D_800CD590_CE190 == 0) {
        D_800CD590_CE190 = 1;
        error = func_8001AEDC_1BADC(&status);
        if (error != 0) {
            D_800EB900_EC500 = 0;
        } else {
            D_800EB900_EC500 = 1;
        }
    }
    if (D_800EB900_EC500 != 0) {
        error = func_8001B078_1BC78(0, &D_800F8C60, 0xC4);
        for (i = 0; i < 4; i++) {
            error |= func_8001B078_1BC78(0xC4 + i * sizeof(GW_PLAYER), &gPlayers[i], sizeof(GW_PLAYER));
        }
        error |= func_8001B078_1BC78(0x194, &GwSystem, sizeof(GW_SYSTEM));
        error |= func_8001B078_1BC78(0x1BC, D_800FD8A8_FE4A8, 0x12);
        error |= func_8001B078_1BC78(0x1CE, D_800FD420_FE020, 0x12);
    }
    GwSystem.chosenMinigameIndex = 0;
    if (error == 0) {
        if (func_8007DC74_7E874() != func_8007DC50_7E850()) {
            error = 1;
        }
    }
    if (D_800F8C60.unk_00 != 5 || error != 0) {
        func_8007DCE8_7E8E8();
    }
    func_800461C8_46DC8();
    if (_CheckFlag(2) != 0) {
        func_8000EA88_F688(0);
    } else {
        func_8000EA88_F688(1);
    }
    return D_800F8C60.unk_00 == 5 && error != 0;
}

void func_8007DF5C_7EB5C(void) {
    if (D_800EB900_EC500 != 0) {
        func_8001AFD8_1BBD8(0, &D_800F8C60, 0x80);
    }
    func_8007DCAC_7E8AC();
}

void func_8007DF98_7EB98(void) {
    if (_CheckFlag(0) != 0) {
        _ClearFlag(0x40);
        if (D_800EB900_EC500 != 0) {
            func_8001AFD8_1BBD8(0, &D_800F8C60, 0xC4);
        }
    } else {
        if (D_800EB900_EC500 != 0) {
            func_8001AFD8_1BBD8(0, &D_800F8C60, 0x80);
        }
    }
    _ClearFlag(0);
    func_8007DCAC_7E8AC();
}

void func_8007E018_7EC18(void) {
    func_80075060_75C60();
    if (D_800EB900_EC500 != 0) {
        func_8001AFD8_1BBD8(0, &D_800F8C60, 0x80);
        func_8001AFD8_1BBD8(0x1BC, D_800FD8A8_FE4A8, 0x12);
    }
    func_8007DCAC_7E8AC();
}

void func_8007E070_7EC70(void) {
    func_800751E0_75DE0();
    if (D_800EB900_EC500 != 0) {
        func_8001AFD8_1BBD8(0, &D_800F8C60, 0x80);
        func_8001AFD8_1BBD8(0x1CE, D_800FD420_FE020, 0x12);
    }
    func_8007DCAC_7E8AC();
}

void func_8007E0C8_7ECC8(void *data) {
    if (D_800EB900_EC500 != 0) {
        func_8001B078_1BC78(0x1BC, data, 0x12);
    }
}

void func_8007E0F8_7ECF8(void *data) {
    if (D_800EB900_EC500 != 0) {
        func_8001B078_1BC78(462, data, 18);
    }
}

void func_8007E128_7ED28(void) {
    func_8007E0C8_7ECC8(D_800FD8A8_FE4A8);
    func_80075144_75D44();
}

void func_8007E150_7ED50(omObjData *object) {
    func_8007E0F8_7ECF8(D_800FD420_FE020);
    func_80075354_75F54();
    func_8007E070_7EC70();
}

void func_8007E180_7ED80(void) {
    s32 i;

    if (D_800EB900_EC500 != 0) {
        func_8001AFD8_1BBD8(0, &D_800F8C60, 0xC4);
        for (i = 0; i < 4; i++) {
            func_8001AFD8_1BBD8(0xC4 + i * sizeof(GW_PLAYER), &gPlayers[i], sizeof(GW_PLAYER));
        }
        func_8001AFD8_1BBD8(0x194, &GwSystem, sizeof(GW_SYSTEM));
    }
    func_8007DCAC_7E8AC();
}

void func_8007E224_7EE24(void) {
    if (D_800EB900_EC500 != 0) {
        func_8001AFD8_1BBD8(0, &D_800F8C60, 0xC4);
    }
    func_8007DCAC_7E8AC();
}

void func_8007E260_7EE60(void) {
    osCreateMesgQueue(&D_800EB918_EC518, D_800EB930_EC530, 8);
    osSetEventMesg(OS_EVENT_PRENMI, &D_800EB918_EC518, (OSMesg)0x29D);
}

void func_8007E2A0_7EEA0(u8 mode, u8 retrace) {
    D_800FA6F8_FB2F8 = retrace;
    D_800F9290_F9E90 = 0;
    D_800FA65C_FB25C = 0;
    D_800FDC6C_FE86C = 0;
    D_800EB910_EC510 = NULL;
    D_800ECAD0_ED6D0 = NULL;
    D_800ECAD4_ED6D4 = NULL;
    D_800ECAD8_ED6D8 = 0;
    D_800ECB00_ED700 = 0;
    osCreateViManager(OS_PRIORITY_VIMGR);
    osViSetMode(&D_800CDF10_CEB10[mode]);
    osViSetYScale(1.0f);
    osViBlack(1);
    osCreateMesgQueue(&D_800EB950_EC550, D_800EB968_EC568, 8);
    osCreateMesgQueue(&D_800EB988_EC588, D_800EB9A0_EC5A0, 8);
    osCreateMesgQueue(&D_800F8F68_F9B68, D_800ECAE0_ED6E0, 8);
    osCreateMesgQueue(&D_800ECB08_ED708, D_800ECB20_ED720, 1);
    osCreateMesgQueue(&D_800F8F40_F9B40, D_800ECB28_ED728, 8);
    osViSetEvent(&D_800EB918_EC518, (OSMesg)0x29A, retrace);
    osSetEventMesg(OS_EVENT_SP, &D_800EB950_EC550, (OSMesg)0x29B);
    osSetEventMesg(OS_EVENT_DP, &D_800EB988_EC588, (OSMesg)0x29C);
    osCreateThread(&D_800EB9C0_EC5C0, 0x13, (void (*)(void *))func_8007E638_7F238, NULL, D_800EBB70_EC770 + SCHED_STACK_SIZE, 0x78);
    osStartThread(&D_800EB9C0_EC5C0);
    while (D_800CF0AC_CFCAC != 0) {
    }
    osCreateThread(&D_800EBF70_ECB70, 0x12, (void (*)(void *))func_8007E754_7F354, NULL, D_800EC120_ECD20 + SCHED_STACK_SIZE, 0x6F);
    osStartThread(&D_800EBF70_ECB70);
    osCreateThread(&D_800EC520_ED120, 0x11, (void (*)(void *))func_8007E8D4_7F4D4, NULL, D_800EC6D0_ED2D0 + SCHED_STACK_SIZE, 0x65);
    osStartThread(&D_800EC520_ED120);
}

void func_8007E4D4_7F0D4(SchedClient *c, OSMesgQueue *mq, s32 mask) {
    OSIntMask prevMask = osSetIntMask(1);

    c->next = D_800EB910_EC510;
    c->mq = mq;
    c->mask = mask;
    D_800EB910_EC510 = c;
    osSetIntMask(prevMask);
    if (mask & 2) {
        if (D_800F9290_F9E90) {
            osSendMesg(mq, (OSMesg)2, OS_MESG_NOBLOCK);
        }
    }
}

void func_8007E560_7F160(SchedClient *c) {
    SchedClient *client;
    SchedClient *prev;
    s32 mask = osSetIntMask(1);

    client = D_800EB910_EC510;
    prev = NULL;
    while (client != NULL) {
        if (client == c) {
            if (prev != NULL) {
                prev->next = c->next;
            } else {
                D_800EB910_EC510 = c->next;
            }
            break;
        }
        prev = client;
        client = client->next;
    }
    osSetIntMask(mask);
}

void func_8007E5DC_7F1DC(s32 event) {
    SchedClient *client;

    for (client = D_800EB910_EC510; client != NULL; client = client->next) {
        if (event & client->mask) {
            osSendMesg(client->mq, (OSMesg)event, OS_MESG_NOBLOCK);
        }
    }
}

void func_8007E638_7F238(void) {
    OSMesg msg;

    while (1) {
        osRecvMesg(&D_800EB918_EC518, &msg, OS_MESG_BLOCK);
        switch ((s32)msg) {
            case 0x29A:
                D_800FDC6C_FE86C++;
                func_8007BEC4_7CAC4();
                func_8007E5DC_7F1DC(1);
                if (D_800F9290_F9E90 != 0) {
                    D_800FA65C_FB25C++;
                    if (D_800FA65C_FB25C >= 36 / D_800FA6F8_FB2F8) {
                        func_800A7C80_A8880();
                    }
                }
                break;
            case 0x29D:
                osViSetYScale(1.0f);
                osViBlack(1);
                func_8007E5DC_7F1DC(2);
                D_800F9290_F9E90 = 1;
                break;
        }
    }
}

void func_8007E754_7F354(void) {
    SchedClient client;
    OSMesgQueue mq;
    OSMesg msgbuf[1];
    ScTask *task = NULL;
    ScTask *gfxTask;
    s32 yieldFlag;

    osCreateMesgQueue(&mq, msgbuf, 1);
    func_8007E4D4_7F0D4(&client, &mq, 1);
    while (TRUE) {
        osRecvMesg(&mq, NULL, OS_MESG_BLOCK);
        if (osRecvMesg(&D_800F8F40_F9B40, (OSMesg *)&task, OS_MESG_NOBLOCK) != 0) {
            continue;
        }
        osWritebackDCacheAll();
        yieldFlag = 0;
        gfxTask = D_800ECAD4_ED6D4;
        if (gfxTask != NULL && D_800ECAD8_ED6D8 == 0) {
            osSpTaskYield();
            yieldFlag = 2;
            osRecvMesg(&D_800EB950_EC550, NULL, OS_MESG_BLOCK);
            if (osSpTaskYielded(&gfxTask->list)) {
                yieldFlag = 1;
            }
        }
        D_800ECAD0_ED6D0 = task;
        osSpTaskLoad(&task->list);
        osSpTaskStartGo(&task->list);
        osRecvMesg(&D_800EB950_EC550, NULL, OS_MESG_BLOCK);
        D_800ECAD0_ED6D0 = NULL;
        if (D_800ECB00_ED700) {
            osSendMesg(&D_800ECB08_ED708, NULL, OS_MESG_BLOCK);
        }
        switch (yieldFlag) {
            case 1:
                osSpTaskLoad(&gfxTask->list);
                osSpTaskStartGo(&gfxTask->list);
                break;
            case 2:
                osSendMesg(&D_800EB950_EC550, (OSMesg)0x29B, OS_MESG_BLOCK);
                break;
        }
        osSendMesg(task->msgQ, task->msg, OS_MESG_BLOCK);
    }
}

void func_8007E8D4_7F4D4(void) {
    ScTask *task = NULL;
    s32 mask;
    s16 id1;
    s16 id2;

    while (TRUE) {
        osRecvMesg(&D_800F8F68_F9B68, (OSMesg *)&task, OS_MESG_BLOCK);
        osWritebackDCacheAll();
        mask = osSetIntMask(OS_IM_NONE);
        if (D_800ECAD0_ED6D0 != NULL) {
            D_800ECB00_ED700 = 1;
            osSetIntMask(mask);
            osRecvMesg(&D_800ECB08_ED708, NULL, OS_MESG_BLOCK);
            mask = osSetIntMask(OS_IM_NONE);
            D_800ECB00_ED700 = 0;
        }
        D_800ECAD4_ED6D4 = task;
        osSpTaskLoad(&task->list);
        osSpTaskStartGo(&task->list);
        osSetIntMask(mask);
        id1 = func_8007C0BC_7CCBC(0, 0, 0xFF);
        id2 = func_8007C0BC_7CCBC(0, 0xFF, 0);
        osRecvMesg(&D_800EB950_EC550, (OSMesg *)&D_800ECAD8_ED6D8, OS_MESG_BLOCK);
        func_8007C134_7CD34(id1);
        mask = osSetIntMask(OS_IM_NONE);
        D_800ECAD4_ED6D4 = NULL;
        D_800ECAD8_ED6D8 = 0;
        osSetIntMask(mask);
        osRecvMesg(&D_800EB988_EC588, NULL, OS_MESG_BLOCK);
        func_8007C134_7CD34(id2);
        osSendMesg(task->msgQ, task->msg, OS_MESG_BLOCK);
        if ((s32)task->msg & 1) {
            func_8007C254_7CE54();
        }
    }
}

// TODO: find SI thread stack size
void func_8007EA50_7F650(void) {
    D_800ED600_EE200 = NULL;
    D_800ED604_EE204 = NULL;
    osCreateMesgQueue(&D_800FA5E0_FB1E0, &D_800ECB50_ED750, 32);
    osSetEventMesg(OS_EVENT_SI, &D_800FA5E0_FB1E0, (OSMesg)32);
    osCreateMesgQueue(&D_800FD3C8_FDFC8, &D_800ECBD0_ED7D0, 32);
    osCreateThread(&D_800ECC50_ED850, 0x14, func_8007ED44_7F944, NULL, &D_800ED600_EE200, HOS_PRIORITY_SIMGR);
    osStartThread(&D_800ECC50_ED850);
}

functionListEntry **func_8007EAF4_7F6F4(functionListEntry *entry) {
    switch (entry->type) {
        case 0:
            return &D_800ED600_EE200;
        case 1:
            return &D_800ED604_EE204;
        default:
            return NULL;
    }
}

/* Function Linked List Insertion */
s32 func_8007EB2C_7F72C(functionListEntry *node) {
    functionListEntry *pYoungest;
    functionListEntry *child;

    // Add node as youngest child of a linked list
    pYoungest = (functionListEntry *)func_8007EAF4_7F6F4(node);
    child = pYoungest->child;
    if (child != NULL) {
        pYoungest = child;
        if (pYoungest->child != NULL) {
            do {
                pYoungest = pYoungest->child;
            } while (pYoungest->child != NULL);
        }
    }
    pYoungest->child = node;
    node->child = NULL;
    return 0;
}

void func_8007EB8C_7F78C(functionListEntry *entry, s16 type, void *func) {
    OSMesg msgBuffer;
    OSMesgQueue mq;
    unkMesg msgOut;

    msgOut.func = (HuSiFunc)&func_8007EB2C_7F72C;
    msgOut.arg = entry;
    msgOut.recvQueue = &mq;
    entry->func = func;
    entry->type = type;

    osCreateMesgQueue(&mq, &msgBuffer, OS_MESG_BLOCK);
    osSendMesg(&D_800FD3C8_FDFC8, &msgOut, OS_MESG_BLOCK);
    osRecvMesg(&mq, NULL, 1);
}

/* Function Linked List Deletion */
s32 func_8007EBFC_7F7FC(functionListEntry *arg0) {
    functionListEntry *var_v0;
    functionListEntry *var_v1;
    functionListEntry **root;

    root = func_8007EAF4_7F6F4(arg0);
    var_v0 = *root;
    var_v1 = NULL;
    // Search until the end of the list
    while (var_v0 != NULL) {
        // Check if the node is the one we're looking for
        if (var_v0 == arg0) {
            // If this wasn't at the start of the list (previous node is nonnull), remove it from the list
            if (var_v1 != NULL) {
                var_v1->child = arg0->child;
            } else {
                // Otherwise set the root of the list to the next node
                *root = arg0->child;
            }
            return 0;
        }
        var_v1 = var_v0;
        var_v0 = var_v0->child;
    }
    return 0;
}

void func_8007EC68_7F868(void *entry) {
    OSMesg msgBuffer;
    OSMesgQueue mq;
    unkMesg msgOut;

    msgOut.func = (HuSiFunc)&func_8007EBFC_7F7FC;
    msgOut.arg = entry;
    msgOut.recvQueue = &mq;

    osCreateMesgQueue(&mq, &msgBuffer, 1);
    osSendMesg(&D_800FD3C8_FDFC8, &msgOut, OS_MESG_BLOCK);
    osRecvMesg(&mq, NULL, OS_MESG_BLOCK);
}

/* Do all functions in functionList of type "type" */
void func_8007ECD0_7F8D0(s16 type) {
    functionListEntry *funcList;

    funcList = NULL;
    switch (type) {
        case 0:
            funcList = D_800ED600_EE200;
            break;
        case 1:
            funcList = D_800ED604_EE204;
            break;
    }
    if (funcList != NULL) {
        do {
            funcList->func();
            funcList = funcList->child;
        } while (funcList != 0);
    }
}

/* Wait for message to do all functions in a global function list
 * or to run custom functions?
 */
void func_8007ED44_7F944(void *arg0) {
    SchedClient client;
    unkMesg *msg;

    func_8007E4D4_7F0D4(&client, &D_800FD3C8_FDFC8, 3);

    while (TRUE) {
        osRecvMesg(&D_800FD3C8_FDFC8, (OSMesg *)&msg, OS_MESG_BLOCK);
        switch ((s32)msg) {
            case 1:
                func_8007ECD0_7F8D0((s16)0);
                break;
            case 2:
                func_8007ECD0_7F8D0((s16)1);
                break;
            default: {
                unkMesg *recvdMsg = msg;

                recvdMsg->ret = recvdMsg->func(recvdMsg->arg);
                if (recvdMsg->recvQueue != NULL) {
                    osSendMesg(recvdMsg->recvQueue, NULL, OS_MESG_BLOCK);
                }
            }
        }
    }
}

s32 func_8007EE0C_7FA0C(unkMesg* msg, void* func, void* arg, s32 type) {
    OSMesgQueue sp10;
    OSMesg sp28;

    msg->func = func;
    msg->arg = arg;
    msg->recvQueue = &sp10;
    osCreateMesgQueue(&sp10, &sp28, 1);
    osSendMesg(&D_800FD3C8_FDFC8, msg, 1);
    switch (type) {
    case 0:
        msg->ret = 0;
        break;
    case 1:
        osRecvMesg(&sp10, 0, 1);
        break;
    case 2:
        while (osRecvMesg(&sp10, 0, 0) != 0) {
            HuPrcVSleep(); //sleep 1 frame
        }
        break;
    }
    return msg->ret;
}
