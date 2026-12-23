#include "common.h"
#include "types.h"

s32 func_8009F800_A0400(ALCSPlayer *seqp) {
    if (seqp->target == NULL) {
        return 0;
    }
    return seqp->uspt / seqp->target->qnpt;
}
