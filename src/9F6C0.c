/* libultra: audio/sl.c (Mario Party 3: src/2.0L). */
#include "common.h"
#include "libfuncs.h"


// Libultra alInit.
void alInit(ALGlobals *g, ALSynConfig *c) {
    if (!alGlobals) {
        alGlobals = g;
        alSynNew(&alGlobals->drvr, c);
    }
}

// Libultra alClose.
void alClose(ALGlobals *glob) {
    if (alGlobals) {
        alSynDelete(&glob->drvr);
        alGlobals = 0;
    }
}

// Libultra alLink.
void alLink(ALLink *ln, ALLink *to) {
    ln->next = to->next;
    ln->prev = to;

    if (to->next) {
        to->next->prev = ln;
    }

    to->next = ln;
}

// Libultra alUnlink.
void alUnlink(ALLink *ln) {
    if (ln->next) {
        ln->next->prev = ln->prev;
    }

    if (ln->prev) {
        ln->prev->next = ln->next;
    }
}
