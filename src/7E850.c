/*
 * Saving to the EEPROM (SL), the scheduler for audio and graphics tasks, and the thread that talks to
 * controllers, Rumble Paks and the EEPROM (SI).
 *
 * Mario Party 3: src/saveload.c, src/nnsched.c and src/siman.c.
 */
#include "common.h"
#include "game/coaster.h"
#include "engine/siman.h"
#include "game/vibrator.h"
#include "engine/debug.h"
#include "game/board.h"
#include "game/save.h"
#include "libfuncs.h"
#include "game/gamework_data.h"
#include "game/sysflag.h"

#define SCHED_STACK_SIZE 0x80 // in u64

// Where the parts of the saved data are in the EEPROM.
#define SAVE_OFS_COMMON 0
#define SAVE_OFS_PLAYER(no) (SAVE_OFS_COMMON + sizeof(GW_COMMON) + (no) * sizeof(GW_PLAYER))
#define SAVE_OFS_SYSTEM 0x194
#define SAVE_OFS_COASTER 0x1BC
#define SAVE_OFS_COASTER_BACKUP 0x1CE
#define SAVE_OFS_CHECKSUM (EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE - 0x10)

#define SAVE_SETTINGS_SIZE 0x80 // the part of GwCommon that does not belong to a board game
#define SAVE_VERSION 5

// Messages of the console's events.
#define SCHED_MESG_RETRACE 0x29A
#define SCHED_MESG_SP 0x29B // the RSP has finished a task
#define SCHED_MESG_DP 0x29C // the RDP has finished drawing
#define SCHED_MESG_PRENMI 0x29D // the reset button was pressed

// What happened to the graphics task when an audio task came in between.
enum {
    GFX_TASK_NONE, // there was none
    GFX_TASK_YIELDED, // it goes on afterwards
    GFX_TASK_DONE // it was just finished
};

enum {
    FGRP_CAMERA,
    FGRP_MINIGAME,
    FGRP_NUTS_1,
    FGRP_NUTS_2,
    FGRP_PLAYER_1,
    FGRP_PLAYER_2
};

extern OSMesgQueue nnResetMesgQ;
extern OSMesg nnResetMesgBuf[];
extern SchedClient *HuSchedClientList;
extern OSMesgQueue HuSchedSpMesgQ;
extern ScTask *nnAudioTaskCur;
extern ScTask *nnGfxTaskCur;
extern s32 nnGfxDoneMesg;
extern s32 nnGfxBusyF;
extern OSMesgQueue nnAudioDoneMesgQ;
extern OSMesgQueue nnRdpMesgQ;
extern void *siEventMesgBuf;
extern void *HuSiMesgBuf;

extern s32 nnResetF;
extern u32 nnRetraceRate;
extern u32 nnResetRetraceCnt;
extern OSViMode nnViModeTbl[];
extern OSMesg HuSchedSpMesgBuf[];
extern OSMesg nnRdpMesgBuf[];
extern OSMesg HuSchedTaskMesgBuf[];
extern OSMesg nnAudioDoneMesgBuf[];
extern OSMesg nnAudioTaskMesgBuf[];

extern OSThread nnEventThread;
extern u64 nnEventStack[SCHED_STACK_SIZE];
extern OSThread nnAudioThread;
extern u64 nnAudioStack[SCHED_STACK_SIZE];
extern OSThread nnGfxThread;
extern u64 nnGfxStack[SCHED_STACK_SIZE];
extern u8 slEepromF; // there is a usable EEPROM; without it saving does nothing
extern s16 slInitF2; // SLInit has run

void ScExecuteAudio(void);
void ScExecuteGraphics(void);
void EventHandler(void);

// Checksum of the saved data.
u16 SLChecksumCalc(void) {
    return GetSaveFileChecksum(0, SAVE_OFS_CHECKSUM);
}

// Reads the checksum from the EEPROM.
u16 SLChecksumRead(void) {
    u16 checksum = 0;

    if (slEepromF) {
        ReadEepromData(SAVE_OFS_CHECKSUM, &checksum, 2);
    }
    return checksum;
}

// Writes the checksum to the EEPROM.
void SLChecksumWrite(void) {
    u16 checksumResult;

    checksumResult = SLChecksumCalc();
    if (slEepromF) {
        WriteEepromData(SAVE_OFS_CHECKSUM, &checksumResult, 2);
    }
}

// Set the game data to its defaults and, if the EEPROM works, write a fresh save file.
void SLInitData(void) {
    GWInit();
    GWInitSaveData();
    GwCommon.totalCoins = 0;
    GwCommon.languageIndex = 2;
    SLSaveCommon();
    SLSaveAll();
    if (slEepromF) {
        WriteEepromData(SAVE_OFS_COASTER, &coasterWork, sizeof(coasterWork));
        WriteEepromData(SAVE_OFS_COASTER_BACKUP, &coasterWorkSave, sizeof(coasterWorkSave));
        SLChecksumWrite();
    }
}

// Boot check: finds the EEPROM, and writes new data if the saved data is damaged.
s32 SLInit(void) {
    s8 isNew;
    s32 i;
    s32 error;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (HuGetPadInserted(i) == 1) {
            break;
        }
    }
    if (i == MAX_PLAYERS) {
        slInitF = 1;
    }
    error = 0;
    if (slInitF2 == 0) {
        slInitF2 = 1;
        error = InitEeprom(&isNew);
        if (error != 0) {
            slEepromF = 0;
        } else {
            slEepromF = 1;
        }
    }
    if (slEepromF) {
        error = ReadEepromData(SAVE_OFS_COMMON, &GwCommon, sizeof(GwCommon));
        for (i = 0; i < MAX_PLAYERS; i++) {
            error |= ReadEepromData(SAVE_OFS_PLAYER(i), &gPlayers[i], sizeof(GW_PLAYER));
        }
        error |= ReadEepromData(SAVE_OFS_SYSTEM, &GwSystem, sizeof(GW_SYSTEM));
        error |= ReadEepromData(SAVE_OFS_COASTER, &coasterWork, sizeof(coasterWork));
        error |= ReadEepromData(SAVE_OFS_COASTER_BACKUP, &coasterWorkSave, sizeof(coasterWorkSave));
    }
    GwSystem.chosenMinigameIndex = 0;
    if (error == 0) {
        if (SLChecksumRead() != SLChecksumCalc()) {
            error = 1;
        }
    }
    if (GwCommon.saveVersion != SAVE_VERSION || error != 0) {
        SLInitData();
    }
    MBDiceValInit();
    if (_CheckFlag(FLAG_STEREO) != 0) {
        HuSndMonoSet(0);
    } else {
        HuSndMonoSet(1);
    }
    return GwCommon.saveVersion == SAVE_VERSION && error != 0;
}

// Saves the settings and records, without what belongs to the board game.
void SLSaveSettings(void) {
    if (slEepromF) {
        WriteEepromData(SAVE_OFS_COMMON, &GwCommon, SAVE_SETTINGS_SIZE);
    }
    SLChecksumWrite();
}

// Saves the settings and records. With FLAG_BOARD_SAVED, what belongs to the board game is saved too, and there is no save
// to go on with any more.
void SLSaveCommon(void) {
    if (_CheckFlag(FLAG_BOARD_SAVED) != 0) {
        _ClearFlag(FLAG_BOARD_SAVE_EXISTS);
        if (slEepromF) {
            WriteEepromData(SAVE_OFS_COMMON, &GwCommon, sizeof(GwCommon));
        }
    } else {
        if (slEepromF) {
            WriteEepromData(SAVE_OFS_COMMON, &GwCommon, SAVE_SETTINGS_SIZE);
        }
    }
    _ClearFlag(FLAG_BOARD_SAVED);
    SLChecksumWrite();
}

// Saves the settings and the game of the Mini-Game Coaster.
void SLSaveCoaster(void) {
    coaster_PosSave();
    if (slEepromF) {
        WriteEepromData(SAVE_OFS_COMMON, &GwCommon, SAVE_SETTINGS_SIZE);
        WriteEepromData(SAVE_OFS_COASTER, &coasterWork, sizeof(coasterWork));
    }
    SLChecksumWrite();
}

// Saves the settings and the copied game of the Mini-Game Coaster.
void SLSaveCoasterBackup(void) {
    coaster_WorkBackup();
    if (slEepromF) {
        WriteEepromData(SAVE_OFS_COMMON, &GwCommon, SAVE_SETTINGS_SIZE);
        WriteEepromData(SAVE_OFS_COASTER_BACKUP, &coasterWorkSave, sizeof(coasterWorkSave));
    }
    SLChecksumWrite();
}

// Reads the saved game of the Mini-Game Coaster.
void SLReadCoaster(CoasterWork *data) {
    if (slEepromF) {
        ReadEepromData(SAVE_OFS_COASTER, data, sizeof(*data));
    }
}

// Reads the saved copy of the Mini-Game Coaster.
void SLReadCoasterBackup(void *data) {
    if (slEepromF) {
        ReadEepromData(SAVE_OFS_COASTER_BACKUP, data, sizeof(CoasterWork));
    }
}

// Loads the game of the Mini-Game Coaster and puts the players on their space.
void SLLoadCoaster(void) {
    SLReadCoaster(&coasterWork);
    coaster_PosLoad();
}

// Goes back to the saved copy of the Mini-Game Coaster game.
void SLLoadCoasterBackup(omObjData *object) {
    SLReadCoasterBackup(&coasterWorkSave);
    coaster_WorkRestore();
    SLSaveCoasterBackup();
}

// Saves the settings, the players and the state of the game.
void SLSaveAll(void) {
    s32 i;

    if (slEepromF) {
        WriteEepromData(SAVE_OFS_COMMON, &GwCommon, sizeof(GwCommon));
        for (i = 0; i < MAX_PLAYERS; i++) {
            WriteEepromData(SAVE_OFS_PLAYER(i), &gPlayers[i], sizeof(GW_PLAYER));
        }
        WriteEepromData(SAVE_OFS_SYSTEM, &GwSystem, sizeof(GW_SYSTEM));
    }
    SLChecksumWrite();
}

// Saves the settings and records, with what belongs to the board game.
void SLSaveCommonAll(void) {
    if (slEepromF) {
        WriteEepromData(SAVE_OFS_COMMON, &GwCommon, sizeof(GwCommon));
    }
    SLChecksumWrite();
}

// Create the queue for the reset button event.
void InitSchedulerEvent(void) {
    osCreateMesgQueue(&nnResetMesgQ, nnResetMesgBuf, 8);
    osSetEventMesg(OS_EVENT_PRENMI, &nnResetMesgQ, (OSMesg)SCHED_MESG_PRENMI);
}

// Set up the video mode, message queues and the three scheduler threads.
void InitScheduler(u8 mode, u8 retrace) {
    nnRetraceRate = retrace;
    nnResetF = 0;
    nnResetRetraceCnt = 0;
    nnRetraceCount = 0;
    HuSchedClientList = NULL;
    nnAudioTaskCur = NULL;
    nnGfxTaskCur = NULL;
    nnGfxDoneMesg = 0;
    nnGfxBusyF = 0;
    osCreateViManager(OS_PRIORITY_VIMGR);
    osViSetMode(&nnViModeTbl[mode]);
    osViSetYScale(1.0f);
    osViBlack(1);
    osCreateMesgQueue(&HuSchedSpMesgQ, HuSchedSpMesgBuf, 8);
    osCreateMesgQueue(&nnRdpMesgQ, nnRdpMesgBuf, 8);
    osCreateMesgQueue(&HuSchedTaskMesgQ, HuSchedTaskMesgBuf, 8);
    osCreateMesgQueue(&nnAudioDoneMesgQ, nnAudioDoneMesgBuf, 1);
    osCreateMesgQueue(&nnAudioTaskMesgQ, nnAudioTaskMesgBuf, 8);
    osViSetEvent(&nnResetMesgQ, (OSMesg)SCHED_MESG_RETRACE, retrace);
    osSetEventMesg(OS_EVENT_SP, &HuSchedSpMesgQ, (OSMesg)SCHED_MESG_SP);
    osSetEventMesg(OS_EVENT_DP, &nnRdpMesgQ, (OSMesg)SCHED_MESG_DP);
    osCreateThread(&nnEventThread, 0x13, (void (*)(void *))EventHandler, NULL, nnEventStack + SCHED_STACK_SIZE, 0x78);
    osStartThread(&nnEventThread);
    while (_osPreNMI != 0) {
    }
    osCreateThread(&nnAudioThread, 0x12, (void (*)(void *))ScExecuteAudio, NULL, nnAudioStack + SCHED_STACK_SIZE, 0x6F);
    osStartThread(&nnAudioThread);
    osCreateThread(&nnGfxThread, 0x11, (void (*)(void *))ScExecuteGraphics, NULL, nnGfxStack + SCHED_STACK_SIZE, 0x65);
    osStartThread(&nnGfxThread);
}

// Add a client that wants messages of the types in mask.
void AddSchedulerClient(SchedClient *c, OSMesgQueue *mq, s32 mask) {
    OSIntMask prevMask = osSetIntMask(OS_IM_NONE);

    c->next = HuSchedClientList;
    c->mq = mq;
    c->mask = mask;
    HuSchedClientList = c;
    osSetIntMask(prevMask);
    if (mask & SCHED_EVENT_RESET) {
        if (nnResetF) {
            osSendMesg(mq, (OSMesg)SCHED_EVENT_RESET, OS_MESG_NOBLOCK);
        }
    }
}

// Take a client off the list.
void RemoveSchedulerClient(SchedClient *c) {
    SchedClient *client;
    SchedClient *prev;
    s32 mask = osSetIntMask(OS_IM_NONE);

    client = HuSchedClientList;
    prev = NULL;
    while (client != NULL) {
        if (client == c) {
            if (prev != NULL) {
                prev->next = c->next;
            } else {
                HuSchedClientList = c->next;
            }
            break;
        }
        prev = client;
        client = client->next;
    }
    osSetIntMask(mask);
}

// Send an event to the message queue of every scheduler client that asked for it.
void EventBroadcast(s32 event) {
    SchedClient *client;

    for (client = HuSchedClientList; client != NULL; client = client->next) {
        if (event & client->mask) {
            osSendMesg(client->mq, (OSMesg)event, OS_MESG_NOBLOCK);
        }
    }
}

// Scheduler thread loop for system events: on each retrace tell the clients, and before a reset blank the screen and stop rumble.
void EventHandler(void) {
    OSMesg msg;

    while (1) {
        osRecvMesg(&nnResetMesgQ, &msg, OS_MESG_BLOCK);
        switch ((s32)msg) {
            case SCHED_MESG_RETRACE:
                nnRetraceCount++;
                HuProfRecordAwaitRsp();
                EventBroadcast(SCHED_EVENT_RETRACE);
                if (nnResetF != 0) {
                    nnResetRetraceCnt++;
                    if (nnResetRetraceCnt >= 36 / nnRetraceRate) {
                        __osSpPcClear();
                    }
                }
                break;
            case SCHED_MESG_PRENMI:
                osViSetYScale(1.0f);
                osViBlack(1);
                EventBroadcast(SCHED_EVENT_RESET);
                nnResetF = 1;
                break;
        }
    }
}

// Thread loop that runs each audio RSP task, yielding a running graphics task and restarting it afterwards.
void ScExecuteAudio(void) {
    SchedClient client;
    OSMesgQueue mq;
    OSMesg msgbuf[1];
    ScTask *task = NULL;
    ScTask *gfxTask;
    s32 gfxStat;

    osCreateMesgQueue(&mq, msgbuf, 1);
    AddSchedulerClient(&client, &mq, SCHED_EVENT_RETRACE);
    while (TRUE) {
        osRecvMesg(&mq, NULL, OS_MESG_BLOCK);
        if (osRecvMesg(&nnAudioTaskMesgQ, (OSMesg *)&task, OS_MESG_NOBLOCK) != 0) {
            continue;
        }
        osWritebackDCacheAll();
        gfxStat = GFX_TASK_NONE;
        gfxTask = nnGfxTaskCur;
        if (gfxTask != NULL && nnGfxDoneMesg == 0) {
            osSpTaskYield();
            gfxStat = GFX_TASK_DONE;
            osRecvMesg(&HuSchedSpMesgQ, NULL, OS_MESG_BLOCK);
            if (osSpTaskYielded(&gfxTask->list)) {
                gfxStat = GFX_TASK_YIELDED;
            }
        }
        nnAudioTaskCur = task;
        osSpTaskLoad(&task->list);
        osSpTaskStartGo(&task->list);
        osRecvMesg(&HuSchedSpMesgQ, NULL, OS_MESG_BLOCK);
        nnAudioTaskCur = NULL;
        if (nnGfxBusyF) {
            osSendMesg(&nnAudioDoneMesgQ, NULL, OS_MESG_BLOCK);
        }
        switch (gfxStat) {
            case GFX_TASK_YIELDED:
                osSpTaskLoad(&gfxTask->list);
                osSpTaskStartGo(&gfxTask->list);
                break;
            case GFX_TASK_DONE:
                osSendMesg(&HuSchedSpMesgQ, (OSMesg)SCHED_MESG_SP, OS_MESG_BLOCK);
                break;
        }
        osSendMesg(task->msgQ, task->msg, OS_MESG_BLOCK);
    }
}

// Thread loop that runs each graphics task on the RSP and RDP and sends its message when done.
void ScExecuteGraphics(void) {
    ScTask *task = NULL;
    s32 mask;
    s16 id1;
    s16 id2;

    while (TRUE) {
        osRecvMesg(&HuSchedTaskMesgQ, (OSMesg *)&task, OS_MESG_BLOCK);
        osWritebackDCacheAll();
        mask = osSetIntMask(OS_IM_NONE);
        if (nnAudioTaskCur != NULL) {
            nnGfxBusyF = 1;
            osSetIntMask(mask);
            osRecvMesg(&nnAudioDoneMesgQ, NULL, OS_MESG_BLOCK);
            mask = osSetIntMask(OS_IM_NONE);
            nnGfxBusyF = 0;
        }
        nnGfxTaskCur = task;
        osSpTaskLoad(&task->list);
        osSpTaskStartGo(&task->list);
        osSetIntMask(mask);
        id1 = HuProfIntSampleStart(0, 0, 0xFF);
        id2 = HuProfIntSampleStart(0, 0xFF, 0);
        osRecvMesg(&HuSchedSpMesgQ, (OSMesg *)&nnGfxDoneMesg, OS_MESG_BLOCK);
        HuProfIntSampleEnd(id1);
        mask = osSetIntMask(OS_IM_NONE);
        nnGfxTaskCur = NULL;
        nnGfxDoneMesg = 0;
        osSetIntMask(mask);
        osRecvMesg(&nnRdpMesgQ, NULL, OS_MESG_BLOCK);
        HuProfIntSampleEnd(id2);
        osSendMesg(task->msgQ, task->msg, OS_MESG_BLOCK);
        // The last display list of a frame.
        if ((s32)task->msg & 1) {
            HuProfDraw();
        }
    }
}

// Creates the queues and the thread that talks to controllers, Rumble Paks and the EEPROM.
void InitSI(void) {
    siClientList = NULL;
    siClientListHead = NULL;
    osCreateMesgQueue(&siEventMesgQ, &siEventMesgBuf, 32);
    osSetEventMesg(OS_EVENT_SI, &siEventMesgQ, (OSMesg)32);
    osCreateMesgQueue(&HuSiMesgQ, &HuSiMesgBuf, 32);
    osCreateThread(&HuSiThread, 0x14, SIProc, NULL, &siClientList, HOS_PRIORITY_SIMGR);
    osStartThread(&HuSiThread);
}

// The head of the client list for an entry's type.
functionListEntry **GetSIClientListTable(functionListEntry *entry) {
    switch (entry->type) {
        case SI_CLIENT_RETRACE:
            return &siClientList;
        case SI_CLIENT_RESET:
            return &siClientListHead;
        default:
            return NULL;
    }
}

// SI thread part of AddSIClient: puts the entry at the end of its list.
s32 _AddSIClient(functionListEntry *node) {
    functionListEntry *pYoungest;
    functionListEntry *child;

    pYoungest = (functionListEntry *)GetSIClientListTable(node);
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

// Register a function to be called by the SI thread, and wait until it is added.
void AddSIClient(functionListEntry *entry, s16 type, void *func) {
    OSMesg msgBuffer;
    OSMesgQueue mq;
    HuSiMessage msgOut;

    msgOut.func = (HuSiFunc)&_AddSIClient;
    msgOut.arg = entry;
    msgOut.recvQueue = &mq;
    entry->func = func;
    entry->type = type;

    osCreateMesgQueue(&mq, &msgBuffer, 1);
    osSendMesg(&HuSiMesgQ, &msgOut, OS_MESG_BLOCK);
    osRecvMesg(&mq, NULL, OS_MESG_BLOCK);
}

// SI thread part of RemoveSIClient: takes the entry off its list.
s32 _RemoveSIClient(functionListEntry *entry) {
    functionListEntry *cur;
    functionListEntry *prev;
    functionListEntry **root;

    root = GetSIClientListTable(entry);
    cur = *root;
    prev = NULL;
    while (cur != NULL) {
        if (cur == entry) {
            if (prev != NULL) {
                prev->child = entry->child;
            } else {
                *root = entry->child;
            }
            return 0;
        }
        prev = cur;
        cur = cur->child;
    }
    return 0;
}

// Unregister a client and wait until it is removed.
void RemoveSIClient(void *entry) {
    OSMesg msgBuffer;
    OSMesgQueue mq;
    HuSiMessage msgOut;

    msgOut.func = (HuSiFunc)&_RemoveSIClient;
    msgOut.arg = entry;
    msgOut.recvQueue = &mq;

    osCreateMesgQueue(&mq, &msgBuffer, 1);
    osSendMesg(&HuSiMesgQ, &msgOut, OS_MESG_BLOCK);
    osRecvMesg(&mq, NULL, OS_MESG_BLOCK);
}

// Call all functions of one list.
void CallSIClient(s16 type) {
    functionListEntry *funcList;

    funcList = NULL;
    switch (type) {
        case SI_CLIENT_RETRACE:
            funcList = siClientList;
            break;
        case SI_CLIENT_RESET:
            funcList = siClientListHead;
            break;
    }
    if (funcList != NULL) {
        do {
            funcList->func();
            funcList = funcList->child;
        } while (funcList != 0);
    }
}

// The SI thread: calls the lists of functions at every retrace and at the reset button, and runs the functions that
// RequestSIFunction sends.
void SIProc(void *unused) {
    SchedClient client;
    HuSiMessage *msg;

    AddSchedulerClient(&client, &HuSiMesgQ, SCHED_EVENT_RETRACE | SCHED_EVENT_RESET);

    while (TRUE) {
        osRecvMesg(&HuSiMesgQ, (OSMesg *)&msg, OS_MESG_BLOCK);
        switch ((s32)msg) {
            case SCHED_EVENT_RETRACE:
                CallSIClient(SI_CLIENT_RETRACE);
                break;
            case SCHED_EVENT_RESET:
                CallSIClient(SI_CLIENT_RESET);
                break;
            default: {
                HuSiMessage *recvdMsg = msg;

                recvdMsg->ret = recvdMsg->func(recvdMsg->arg);
                if (recvdMsg->recvQueue != NULL) {
                    osSendMesg(recvdMsg->recvQueue, NULL, OS_MESG_BLOCK);
                }
            }
        }
    }
}

// Run a function on the SI thread and return its result. type is SI_WAIT_*; with SI_WAIT_NONE the result is 0.
s32 RequestSIFunction(HuSiMessage *msg, void *func, void *arg, s32 type) {
    OSMesgQueue mesgQueue;
    OSMesg mesgBuf;

    msg->func = func;
    msg->arg = arg;
    msg->recvQueue = &mesgQueue;
    osCreateMesgQueue(&mesgQueue, &mesgBuf, 1);
    osSendMesg(&HuSiMesgQ, msg, OS_MESG_BLOCK);
    switch (type) {
        case SI_WAIT_NONE:
            msg->ret = 0;
            break;
        case SI_WAIT_BLOCK:
            osRecvMesg(&mesgQueue, NULL, OS_MESG_BLOCK);
            break;
        case SI_WAIT_SLEEP:
            while (osRecvMesg(&mesgQueue, NULL, OS_MESG_NOBLOCK) != 0) {
                HuPrcVSleep();
            }
            break;
    }
    return msg->ret;
}
