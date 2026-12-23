#include "common.h"
#include "PR/n_libaudio.h"
#include "types.h"

void func_800A0B18_A1718(ALEventQueue *evtq, ALEventListItem *item);

void func_8009FFB8_A0BB8(N_ALCSPlayer *seqp);
char func_8009EE40_9FA40(void *seq, s32 *deltaTicks);
void func_800A0988_A1588(N_ALCSPlayer *seqp, N_ALEvent *evt);
void func_800A0BA8_A17A8(N_ALCSPlayer *seqp, f32 tempo);

INCLUDE_ASM("asm/nonmatchings/A0580", func_8009F980_A0580);

INCLUDE_ASM("asm/nonmatchings/A0580", func_8009FAF0_A06F0);

void func_8009FFB8_A0BB8(N_ALCSPlayer *seqp) {
    N_ALEvent evt;
    s32 deltaTicks;

    if (seqp->state != AL_PLAYING || seqp->target == NULL) {
        return;
    }
    if (!func_8009EE40_9FA40(seqp->target, &deltaTicks)) {
        return;
    }
    evt.type = AL_SEQ_REF_EVT;
    func_8009E884_9F484((ALEventQueue *)&seqp->evtq, (ALEvent *)&evt, deltaTicks * seqp->uspt);
}

INCLUDE_ASM("asm/nonmatchings/A0580", func_800A002C_A0C2C);

INCLUDE_ASM("asm/nonmatchings/A0580", func_800A012C_A0D2C);

void func_800A0988_A1588(N_ALCSPlayer *seqp, N_ALEvent *event) {
    ALTempoEvent *tevt = &event->msg.tempo;
    N_ALEvent evt;
    s32 tempo;
    s32 oldUspt;
    u32 ticks;
    ALMicroTime tempDelta, curDelta = 0;
    ALEventListItem *thisNode, *nextNode, *firstTemp = 0;

    if (event->msg.tempo.status == AL_MIDI_Meta) {
        if (event->msg.tempo.type == AL_MIDI_META_TEMPO) {
            oldUspt = seqp->uspt;
            tempo = (tevt->byte1 << 16) | (tevt->byte2 << 8) | (tevt->byte3 << 0);
            func_800A0BA8_A17A8(seqp, (f32)tempo);

            thisNode = (ALEventListItem *)seqp->evtq.allocList.next;
            while (thisNode) {
                curDelta += thisNode->delta;
                nextNode = (ALEventListItem *)thisNode->node.next;
                if (thisNode->evt.type == AL_CSP_NOTEOFF_EVT) {
                    func_8009EB3C_9F73C((ALLink *)thisNode);

                    if (firstTemp) {
                        func_8009EB1C_9F71C((ALLink *)thisNode, (ALLink *)firstTemp);
                    } else {
                        thisNode->node.next = 0;
                        thisNode->node.prev = 0;
                        firstTemp = thisNode;
                    }
                    tempDelta = curDelta;
                    if (nextNode) {
                        curDelta -= thisNode->delta;
                        nextNode->delta += thisNode->delta;
                    }
                    thisNode->delta = tempDelta;
                }
                thisNode = nextNode;
            }

            thisNode = firstTemp;
            while (thisNode) {
                nextNode = (ALEventListItem *)thisNode->node.next;
                ticks = thisNode->delta / oldUspt;
                thisNode->delta = ticks * seqp->uspt;
                func_800A0B18_A1718(&seqp->evtq, thisNode);
                thisNode = nextNode;
            }
        }
    }
}

void func_800A0B18_A1718(ALEventQueue *evtq, ALEventListItem *item) {
    OSIntMask mask;
    ALLink *node;
    ALEventListItem *nextItem;

    mask = osSetIntMask(OS_IM_NONE);
    for (node = &evtq->allocList; node != 0; node = node->next) {
        if (!node->next) {
            func_8009EB1C_9F71C((ALLink *)item, node);
            break;
        } else {
            nextItem = (ALEventListItem *)node->next;
            if (item->delta < nextItem->delta) {
                nextItem->delta -= item->delta;
                func_8009EB1C_9F71C((ALLink *)item, node);
                break;
            }
            item->delta -= nextItem->delta;
        }
    }
    osSetIntMask(mask);
}

void func_800A0BA8_A17A8(N_ALCSPlayer *seqp, f32 tempo) {
    if (seqp->target) {
        seqp->uspt = (s32)((f32)tempo * seqp->target->qnpt);
    } else {
        seqp->uspt = 488;
    }
}
