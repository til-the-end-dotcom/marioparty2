#include "common.h"

extern ALGlobals *D_800CDE50_CEA50;

void func_8009EAC0_9F6C0(ALGlobals *g, ALSynConfig *c) {
    if (!D_800CDE50_CEA50) {
        D_800CDE50_CEA50 = g;
        func_800A0F70_A1B70(&D_800CDE50_CEA50->drvr, c);
    }
}

void func_8009EAEC_9F6EC(ALGlobals *glob) {
    if (D_800CDE50_CEA50) {
        func_800A15B0_A21B0(&glob->drvr);
        D_800CDE50_CEA50 = 0;
    }
}

void func_8009EB1C_9F71C(ALLink *ln, ALLink *to) {
    ln->next = to->next;
    ln->prev = to;

    if (to->next) {
        to->next->prev = ln;
    }

    to->next = ln;
}

void func_8009EB3C_9F73C(ALLink *ln) {
    if (ln->next) {
        ln->next->prev = ln->prev;
    }

    if (ln->prev) {
        ln->prev->next = ln->next;
    }
}
