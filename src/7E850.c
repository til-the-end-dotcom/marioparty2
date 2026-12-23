#include "common.h"
#include "engine/siman.h"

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

u16 func_8007DC50_7E850(void) {
    return GetSaveFileChecksum(0, (EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE) - 0x10);
}

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007DC74_7E874);

extern u8 D_800EB900_EC500;

void func_8007DCAC_7E8AC(void) {
    u16 checksumResult;

    checksumResult = func_8007DC50_7E850();
    if (D_800EB900_EC500 != 0) {
        func_8001AFD8_1BBD8((EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE) - 0x10, &checksumResult, 2);
    }
}

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007DCE8_7E8E8);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007DD68_7E968);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007DF5C_7EB5C);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007DF98_7EB98);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E018_7EC18);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E070_7EC70);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E0C8_7ECC8);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E0F8_7ECF8);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E128_7ED28);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E150_7ED50);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E180_7ED80);

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E224_7EE24);

void func_8007E260_7EE60(void) {
    osCreateMesgQueue(&D_800EB918_EC518, D_800EB930_EC530, 8);
    osSetEventMesg(OS_EVENT_PRENMI, &D_800EB918_EC518, (OSMesg)0x29D);
}

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E2A0_7EEA0);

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

INCLUDE_ASM("asm/nonmatchings/7E850", func_8007E638_7F238);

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
