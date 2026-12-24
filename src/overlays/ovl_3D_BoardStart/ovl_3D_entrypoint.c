/*
 * The entry of the overlay between a board and its scenes: picks the start function by the number it was
 * started with.
 */
#include "common.h"
#include "game/board.h"

void boardStart_BoardInit(void);
void boardStart_NextOvlCall(void);
void boardStart_TestInit(void);

static OvlEntrypoint boardStart_overlayTable[] = {
    {0, &boardStart_BoardInit},
    {1, &boardStart_NextOvlCall},
    {2, &boardStart_TestInit},
    {-1, 0},
};

// Runs the start function.
void boardStart_OvlEntry(void) {
    ovlEventCall(boardStart_overlayTable, omovlevtno);
}

