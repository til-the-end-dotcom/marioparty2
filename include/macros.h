#ifndef _MACROS_H_
#define _MACROS_H_

#define SCREEN_WIDTH 320.0f
#define SCREEN_HEIGHT 240.0f
#define SCREEN_WIDTH_CENTER (SCREEN_WIDTH / 2.0f)
#define SCREEN_HEIGHT_CENTER (SCREEN_HEIGHT / 2.0f)
#define ASPECT_RATIO (4.0f / 3.0f)

#include "include_asm.h"

#define MAX_PLAYERS 4
#define ARRAY_COUNT(arr) (s32)(sizeof(arr) / sizeof(arr[0]))

#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif

#define ALIGN_16(size) (((size) + 0x1F) & ~0xF)

#define IS_DEBUG_PANIC(statement, file, line) do {} while(1)
#define ASSERT(condition) \
    if (!(condition)) { \
        IS_DEBUG_PANIC("Assertion failed: " #condition, __FILE__, __LINE__); \
    }

#define MB_MAX_PLAYERS 4

#endif