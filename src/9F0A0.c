#include "common.h"
#include "types.h"

void func_8009E574_9F174(ALBank *bank, s32 offset, s32 table);
void func_8009E620_9F220(ALInstrument *inst, s32 offset, s32 table);
void func_8009E6B4_9F2B4(ALSound *s, s32 offset, s32 table);
void func_8009E70C_9F30C(ALWaveTable *w, s32 offset, s32 table);
void func_8009EC00_9F800(void *src, void *dst, s32 len);

void func_8009E4A0_9F0A0(ALSeqFile *file, u8 *base) {
    s32 i;

    for (i = 0; i < file->seqCount; i++) {
        file->seqArray[i].offset = (u8 *)((u32)file->seqArray[i].offset + (u32)base);
    }
}

void func_8009E4E0_9F0E0(ALBankFile *file, u8 *table) {
    s32 offset = (s32)file;
    s32 woffset = (s32)table;
    s32 i;

    if (file->revision != AL_BANK_VERSION) {
        return;
    }

    for (i = 0; i < file->bankCount; i++) {
        file->bankArray[i] = (ALBank *)((u8 *)file->bankArray[i] + offset);
        if (file->bankArray[i]) {
            func_8009E574_9F174(file->bankArray[i], offset, woffset);
        }
    }
}

void func_8009E574_9F174(ALBank *bank, s32 offset, s32 table) {
    s32 i;

    if (bank->flags) {
        return;
    }
    bank->flags = 1;
    if (bank->percussion) {
        bank->percussion = (ALInstrument *)((u8 *)bank->percussion + offset);
        func_8009E620_9F220(bank->percussion, offset, table);
    }
    for (i = 0; i < bank->instCount; i++) {
        bank->instArray[i] = (ALInstrument *)((u8 *)bank->instArray[i] + offset);
        if (bank->instArray[i]) {
            func_8009E620_9F220(bank->instArray[i], offset, table);
        }
    }
}

void func_8009E620_9F220(ALInstrument *inst, s32 offset, s32 table) {
    s32 i;

    if (inst->flags) {
        return;
    }
    inst->flags = 1;
    for (i = 0; i < inst->soundCount; i++) {
        inst->soundArray[i] = (ALSound *)((u8 *)inst->soundArray[i] + offset);
        func_8009E6B4_9F2B4(inst->soundArray[i], offset, table);
    }
}

void func_8009E6B4_9F2B4(ALSound *s, s32 offset, s32 table) {
    if (s->flags) {
        return;
    }
    s->flags = 1;
    s->envelope = (ALEnvelope *)((u8 *)s->envelope + offset);
    s->keyMap = (ALKeyMap *)((u8 *)s->keyMap + offset);
    s->wavetable = (ALWaveTable *)((u8 *)s->wavetable + offset);
    func_8009E70C_9F30C(s->wavetable, offset, table);
}

void func_8009E70C_9F30C(ALWaveTable *w, s32 offset, s32 table) {
    if (w->flags) {
        return;
    }
    w->flags = 1;
    w->base += table;
    if (w->type == AL_ADPCM_WAVE) {
        w->waveInfo.adpcmWave.book = (ALADPCMBook *)((u8 *)w->waveInfo.adpcmWave.book + offset);
        if (w->waveInfo.adpcmWave.loop) {
            w->waveInfo.adpcmWave.loop = (ALADPCMloop *)((u8 *)w->waveInfo.adpcmWave.loop + offset);
        }
    } else if (w->type == AL_RAW16_WAVE) {
        if (w->waveInfo.rawWave.loop) {
            w->waveInfo.rawWave.loop = (ALRawLoop *)((u8 *)w->waveInfo.rawWave.loop + offset);
        }
    }
}

void func_8009E770_9F370(ALEventQueue *evtq, ALEventListItem *items, s32 itemCount) {
    s32 i;

    evtq->eventCount = 0;
    evtq->allocList.next = 0;
    evtq->allocList.prev = 0;
    evtq->freeList.next = 0;
    evtq->freeList.prev = 0;
    for (i = 0; i < itemCount; i++) {
        func_8009EB1C_9F71C((ALLink *)&items[i], &evtq->freeList);
    }
}

ALMicroTime func_8009E7EC_9F3EC(ALEventQueue *evtq, ALEvent *evt) {
    ALEventListItem *item;
    ALMicroTime delta;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    item = (ALEventListItem *)evtq->allocList.next;
    if (item) {
        func_8009EB3C_9F73C((ALLink *)item);
        func_8009EC00_9F800(&item->evt, evt, sizeof(*evt));
        func_8009EB1C_9F71C((ALLink *)item, &evtq->freeList);
        delta = item->delta;
    } else {
        evt->type = -1;
        delta = 0;
    }
    osSetIntMask(mask);
    return delta;
}

void func_8009E884_9F484(ALEventQueue *evtq, ALEvent *evt, ALMicroTime delta) {
    ALEventListItem *item;
    ALEventListItem *nextItem;
    ALLink *node;
    s32 postAtEnd = 0;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    item = (ALEventListItem *)evtq->freeList.next;
    if (!item) {
        osSetIntMask(mask);
        return;
    }
    func_8009EB3C_9F73C((ALLink *)item);
    func_8009EC00_9F800(evt, &item->evt, sizeof(*evt));
    if (delta == AL_EVTQ_END) {
        postAtEnd = -1;
    }
    for (node = &evtq->allocList; node != 0; node = node->next) {
        if (!node->next) {
            if (postAtEnd) {
                item->delta = 0;
            } else {
                item->delta = delta;
            }
            func_8009EB1C_9F71C((ALLink *)item, node);
            break;
        } else {
            nextItem = (ALEventListItem *)node->next;
            if (delta < nextItem->delta) {
                item->delta = delta;
                nextItem->delta -= delta;
                func_8009EB1C_9F71C((ALLink *)item, node);
                break;
            }
            delta -= nextItem->delta;
        }
    }
    osSetIntMask(mask);
}

void func_8009E990_9F590(ALEventQueue *evtq) {
    ALLink *thisNode;
    ALLink *nextNode;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    thisNode = evtq->allocList.next;
    while (thisNode != 0) {
        nextNode = thisNode->next;
        func_8009EB3C_9F73C(thisNode);
        func_8009EB1C_9F71C(thisNode, &evtq->freeList);
        thisNode = nextNode;
    }
    osSetIntMask(mask);
}

void func_8009EA08_9F608(ALEventQueue *evtq, s16 type) {
    ALLink *thisNode;
    ALLink *nextNode;
    ALEventListItem *thisItem;
    ALEventListItem *nextItem;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    thisNode = evtq->allocList.next;
    while (thisNode != 0) {
        nextNode = thisNode->next;
        thisItem = (ALEventListItem *)thisNode;
        nextItem = (ALEventListItem *)nextNode;
        if (thisItem->evt.type == type) {
            if (nextItem) {
                nextItem->delta += thisItem->delta;
            }
            func_8009EB3C_9F73C(thisNode);
            func_8009EB1C_9F71C(thisNode, &evtq->freeList);
        }
        thisNode = nextNode;
    }
    osSetIntMask(mask);
}
