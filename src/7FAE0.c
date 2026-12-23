#include "common.h"

typedef struct {
    /* 0x00 */ ALVoice voice;
    /* 0x1C */ ALSound *sound;
    /* 0x20 */ s16 priority;
    /* 0x24 */ f32 pitch;
    /* 0x28 */ s32 state;
    /* 0x2C */ s16 vol;
    /* 0x2E */ ALPan pan;
    /* 0x2F */ u8 fxMix;
} UnkSndState;

typedef struct {
    /* 0x00 */ s16 type;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ void *state;
    /* 0x08 */ union {
        ALPan pan;
        s16 vol;
        f32 pitch;
        u8 fxMix;
        char unk08[8];
    } data;
} UnkSndpEvent;

typedef struct {
    /* 0x00 */ ALPlayer node;
    /* 0x14 */ ALEventQueue evtq;
    /* 0x28 */ UnkSndpEvent nextEvent;
    /* 0x38 */ ALSynth *drvr;
    /* 0x3C */ s32 target;
    /* 0x40 */ UnkSndState *sndState;
    /* 0x44 */ s32 maxSounds;
    /* 0x48 */ s32 frameTime;
    /* 0x4C */ s32 nextDelta;
    /* 0x50 */ s32 curTime;
} UnkSndPlayer;

typedef struct {
    /* 0x00 */ ALLink node;
    /* 0x08 */ s32 delta;
    /* 0x0C */ UnkSndpEvent evt;
} UnkSndpEventListItem;

s32 func_8007F020_7FC20(UnkSndPlayer *sndp);
void func_8007F0B4_7FCB4(UnkSndPlayer *, UnkSndpEvent *);
s32 func_8009E7EC_9F3EC(ALEventQueue *, void *);
void func_8009E884_9F484(ALEventQueue *, void *, s32);
void func_8007F52C_8012C(ALEventQueue *evtq, void *state);

INCLUDE_ASM("asm/nonmatchings/7FAE0", func_8007EEE0_7FAE0);

s32 func_8007F020_7FC20(UnkSndPlayer *sndp) {
    UnkSndpEvent evt;

    do {
        switch (sndp->nextEvent.type) {
            case 5:
                evt.type = 5;
                evt.state = (void *)-1;
                func_8009E884_9F484(&sndp->evtq, &evt, sndp->frameTime);
                break;
            default:
                func_8007F0B4_7FCB4(sndp, &sndp->nextEvent);
                break;
        }
        sndp->nextDelta = func_8009E7EC_9F3EC(&sndp->evtq, &sndp->nextEvent);
    } while (sndp->nextDelta == 0);
    sndp->curTime += sndp->nextDelta;
    return sndp->nextDelta;
}

INCLUDE_ASM("asm/nonmatchings/7FAE0", func_8007F0B4_7FCB4);

void func_8007F52C_8012C(ALEventQueue *evtq, void *state) {
    ALLink *thisNode;
    ALLink *nextNode;
    UnkSndpEventListItem *thisItem;
    UnkSndpEventListItem *nextItem;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    thisNode = evtq->allocList.next;
    while (thisNode != NULL) {
        nextNode = thisNode->next;
        thisItem = (UnkSndpEventListItem *)thisNode;
        nextItem = (UnkSndpEventListItem *)nextNode;
        if (thisItem->evt.state == state) {
            if (nextItem != NULL) {
                nextItem->delta += thisItem->delta;
            }
            func_8009EB3C_9F73C(thisNode);
            func_8009EB1C_9F71C(thisNode, &evtq->freeList);
        }
        thisNode = nextNode;
    }
    osSetIntMask(mask);
}

INCLUDE_ASM("asm/nonmatchings/7FAE0", func_8007F5D4_801D4);
