/* libultra: audio/bnkf.c and audio/event.c. Mario Party 3: src/2.0L. */
#include "common.h"
#include "types.h"
#include "libfuncs.h"

void _bnkfPatchBank(ALBank *bank, s32 offset, s32 table);
void _bnkfPatchInst(ALInstrument *inst, s32 offset, s32 table);
void _bnkfPatchSound(ALSound *s, s32 offset, s32 table);
void _bnkfPatchWaveTable(ALWaveTable *w, s32 offset, s32 table);

// Libultra alSeqFileNew.
void alSeqFileNew(ALSeqFile *file, u8 *base) {
    s32 i;

    for (i = 0; i < file->seqCount; i++) {
        file->seqArray[i].offset = (u8 *)((u32)file->seqArray[i].offset + (u32)base);
    }
}

// Libultra alBnkfNew.
void alBnkfNew(ALBankFile *file, u8 *table) {
    s32 offset = (s32)file;
    s32 woffset = (s32)table;
    s32 i;

    if (file->revision != AL_BANK_VERSION) {
        return;
    }

    for (i = 0; i < file->bankCount; i++) {
        file->bankArray[i] = (ALBank *)((u8 *)file->bankArray[i] + offset);
        if (file->bankArray[i]) {
            _bnkfPatchBank(file->bankArray[i], offset, woffset);
        }
    }
}

// Libultra _bnkfPatchBank.
void _bnkfPatchBank(ALBank *bank, s32 offset, s32 table) {
    s32 i;

    if (bank->flags) {
        return;
    }
    bank->flags = 1;
    if (bank->percussion) {
        bank->percussion = (ALInstrument *)((u8 *)bank->percussion + offset);
        _bnkfPatchInst(bank->percussion, offset, table);
    }
    for (i = 0; i < bank->instCount; i++) {
        bank->instArray[i] = (ALInstrument *)((u8 *)bank->instArray[i] + offset);
        if (bank->instArray[i]) {
            _bnkfPatchInst(bank->instArray[i], offset, table);
        }
    }
}

// Libultra _bnkfPatchInst.
void _bnkfPatchInst(ALInstrument *inst, s32 offset, s32 table) {
    s32 i;

    if (inst->flags) {
        return;
    }
    inst->flags = 1;
    for (i = 0; i < inst->soundCount; i++) {
        inst->soundArray[i] = (ALSound *)((u8 *)inst->soundArray[i] + offset);
        _bnkfPatchSound(inst->soundArray[i], offset, table);
    }
}

// Libultra _bnkfPatchSound.
void _bnkfPatchSound(ALSound *s, s32 offset, s32 table) {
    if (s->flags) {
        return;
    }
    s->flags = 1;
    s->envelope = (ALEnvelope *)((u8 *)s->envelope + offset);
    s->keyMap = (ALKeyMap *)((u8 *)s->keyMap + offset);
    s->wavetable = (ALWaveTable *)((u8 *)s->wavetable + offset);
    _bnkfPatchWaveTable(s->wavetable, offset, table);
}

// Libultra _bnkfPatchWaveTable.
void _bnkfPatchWaveTable(ALWaveTable *w, s32 offset, s32 table) {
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

// Libultra alEvtqNew.
void alEvtqNew(ALEventQueue *evtq, ALEventListItem *items, s32 itemCount) {
    s32 i;

    evtq->eventCount = 0;
    evtq->allocList.next = 0;
    evtq->allocList.prev = 0;
    evtq->freeList.next = 0;
    evtq->freeList.prev = 0;
    for (i = 0; i < itemCount; i++) {
        alLink((ALLink *)&items[i], &evtq->freeList);
    }
}

// Libultra alEvtqNextEvent.
ALMicroTime alEvtqNextEvent(ALEventQueue *evtq, ALEvent *evt) {
    ALEventListItem *item;
    ALMicroTime delta;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    item = (ALEventListItem *)evtq->allocList.next;
    if (item) {
        alUnlink((ALLink *)item);
        alCopy(&item->evt, evt, sizeof(*evt));
        alLink((ALLink *)item, &evtq->freeList);
        delta = item->delta;
    } else {
        evt->type = -1;
        delta = 0;
    }
    osSetIntMask(mask);
    return delta;
}

// Libultra alEvtqPostEvent.
void alEvtqPostEvent(ALEventQueue *evtq, ALEvent *evt, ALMicroTime delta) {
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
    alUnlink((ALLink *)item);
    alCopy(evt, &item->evt, sizeof(*evt));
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
            alLink((ALLink *)item, node);
            break;
        } else {
            nextItem = (ALEventListItem *)node->next;
            if (delta < nextItem->delta) {
                item->delta = delta;
                nextItem->delta -= delta;
                alLink((ALLink *)item, node);
                break;
            }
            delta -= nextItem->delta;
        }
    }
    osSetIntMask(mask);
}

// Libultra alEvtqFlush.
void alEvtqFlush(ALEventQueue *evtq) {
    ALLink *thisNode;
    ALLink *nextNode;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    thisNode = evtq->allocList.next;
    while (thisNode != 0) {
        nextNode = thisNode->next;
        alUnlink(thisNode);
        alLink(thisNode, &evtq->freeList);
        thisNode = nextNode;
    }
    osSetIntMask(mask);
}

// Libultra alEvtqFlushType.
void alEvtqFlushType(ALEventQueue *evtq, s16 type) {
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
            alUnlink(thisNode);
            alLink(thisNode, &evtq->freeList);
        }
        thisNode = nextNode;
    }
    osSetIntMask(mask);
}
