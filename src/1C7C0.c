/*
 * Crash screen: a thread waits for another thread to fault and then draws its registers into the frame
 * buffers.
 */
#include "common.h"

// The three frame buffers that HuFrameBufTbl points at.
#define FRAME_BUFFER_0 ((u16 *)0x80360000)
#define FRAME_BUFFER_1 ((u16 *)0x80385800)
#define FRAME_BUFFER_2 ((u16 *)0x803AB000)

extern OSMesgQueue HuCrashMesgQ;
extern OSMesg HuCrashMesgBuf;
extern OSThread HuCrashThread;
extern u64 HuCrashThreadStack[];
extern u16 HuCrashFontTbl[]; // 64 dots per character, for the crash screen

OSThread *__osGetCurrFaultedThread(void);
void HuCrashPrint(char *str, s16 x, s16 y);
void HuCrashStringDraw(char *str, u16 *frameBuffer, s16 x, s16 y, s16 isWhite);
void HuCrashCharDraw(s16 c, u16 *frameBuffer, s16 x, s16 y, s16 isWhite);

// Shows the registers of a thread that has crashed.
void HuCrashScreenDraw(OSThread *thread) {
    char str[128];
    char reg1[128];
    char reg2[128];
    char reg3[128];

    osDestroyThread(&swapChainThread);
    sprintf(str, "Fault in thread %d:", thread->id);
    HuCrashPrint(str, 20, 16);
    sprintf(str, "epc\t\t0x%08x", thread->context.pc);
    HuCrashPrint(str, 20, 24);
    sprintf(reg1, "%016llx", thread->context.at);
    sprintf(reg2, "%016llx", thread->context.v0);
    sprintf(reg3, "%016llx", thread->context.v1);
    sprintf(str, "at %s v0 %s v1 %s", reg1 + 8, reg2 + 8, reg3 + 8);
    HuCrashPrint(str, 20, 32);
    sprintf(reg1, "%016llx", thread->context.a0);
    sprintf(reg2, "%016llx", thread->context.a1);
    sprintf(reg3, "%016llx", thread->context.a2);
    sprintf(str, "a0 %s a1 %s a2 %s", reg1 + 8, reg2 + 8, reg3 + 8);
    HuCrashPrint(str, 20, 40);
    sprintf(reg1, "%016llx", thread->context.a3);
    sprintf(reg2, "%016llx", thread->context.t0);
    sprintf(reg3, "%016llx", thread->context.t1);
    sprintf(str, "a3 %s t0 %s t1 %s", reg1 + 8, reg2 + 8, reg3 + 8);
    HuCrashPrint(str, 20, 48);
    sprintf(reg1, "%016llx", thread->context.t2);
    sprintf(reg2, "%016llx", thread->context.t3);
    sprintf(reg3, "%016llx", thread->context.t4);
    sprintf(str, "t2 %s t3 %s t4 %s", reg1 + 8, reg2 + 8, reg3 + 8);
    HuCrashPrint(str, 20, 56);
    sprintf(reg1, "%016llx", thread->context.t5);
    sprintf(reg2, "%016llx", thread->context.t6);
    sprintf(reg3, "%016llx", thread->context.t7);
    sprintf(str, "t5 %s t6 %s t7 %s", reg1 + 8, reg2 + 8, reg3 + 8);
    HuCrashPrint(str, 20, 64);
    sprintf(reg1, "%016llx", thread->context.s0);
    sprintf(reg2, "%016llx", thread->context.s1);
    sprintf(reg3, "%016llx", thread->context.s2);
    sprintf(str, "s0 %s s1 %s s2 %s", reg1 + 8, reg2 + 8, reg3 + 8);
    HuCrashPrint(str, 20, 72);
    sprintf(reg1, "%016llx", thread->context.s3);
    sprintf(reg2, "%016llx", thread->context.s4);
    sprintf(reg3, "%016llx", thread->context.s5);
    sprintf(str, "s3 %s s4 %s s5 %s", reg1 + 8, reg2 + 8, reg3 + 8);
    HuCrashPrint(str, 20, 80);
    sprintf(reg1, "%016llx", thread->context.s6);
    sprintf(reg2, "%016llx", thread->context.s7);
    sprintf(reg3, "%016llx", thread->context.t8);
    sprintf(str, "s6 %s s7 %s t8 %s", reg1 + 8, reg2 + 8, reg3 + 8);
    HuCrashPrint(str, 20, 88);
    sprintf(reg1, "%016llx", thread->context.t9);
    sprintf(reg2, "%016llx", thread->context.gp);
    sprintf(reg3, "%016llx", thread->context.sp);
    sprintf(str, "t9 %s gp %s sp %s", reg1 + 8, reg2 + 8, reg3 + 8);
    HuCrashPrint(str, 20, 96);
    sprintf(reg1, "%016llx", thread->context.s8);
    sprintf(reg2, "%016llx", thread->context.ra);
    sprintf(str, "s8 %s ra %s", reg1 + 8, reg2 + 8);
    HuCrashPrint(str, 20, 104);
    sprintf(str, "eDataNo %03d Phase %02x", omovl, omOvlChangeStage);
    HuCrashPrint(str, 20, 120);
    sprintf(str, "Prog %08x", omObjFuncCur);
    HuCrashPrint(str, 20, 128);
    osViSetYScale(1.0f);
    osViBlack(FALSE);
    while (TRUE) {
    }
}

// Prints a string with a shadow into all three frame buffers.
void HuCrashPrint(char *str, s16 x, s16 y) {
    HuCrashStringDraw(str, FRAME_BUFFER_0, x + 1, y + 1, FALSE);
    HuCrashStringDraw(str, FRAME_BUFFER_1, x + 1, y + 1, FALSE);
    HuCrashStringDraw(str, FRAME_BUFFER_2, x + 1, y + 1, FALSE);
    HuCrashStringDraw(str, FRAME_BUFFER_0, x, y, TRUE);
    HuCrashStringDraw(str, FRAME_BUFFER_1, x, y, TRUE);
    HuCrashStringDraw(str, FRAME_BUFFER_2, x, y, TRUE);
}

// Draws a string into a frame buffer.
void HuCrashStringDraw(char *str, u16 *frameBuffer, s16 x, s16 y, s16 isWhite) {
    s16 curX = x;

    osWritebackDCacheAll();
    while (*str != 0) {
        HuCrashCharDraw(*str, frameBuffer, curX, y, isWhite);
        str++;
        curX += 8;
    }
    osWritebackDCacheAll();
}

// Draws one 8x8 character into a frame buffer.
void HuCrashCharDraw(s16 c, u16 *frameBuffer, s16 x, s16 y, s16 isWhite) {
    s16 *pixel;
    s16 dot = 0;
    s16 row;
    s16 col;

    for (row = 0; row < 8; row++) {
        pixel = (s16 *)frameBuffer + (y + row) * 320 + x;
        for (col = 0; col < 8; col++) {
            if (HuCrashFontTbl[c * 64 + dot] != 0) {
                if (!isWhite) {
                    *pixel = 1;
                } else {
                    *pixel = 0xF801;
                }
            }
            pixel++;
            dot++;
        }
    }
}

// Waits for a thread to crash and then shows the crash screen.
void HuCrashThreadProc(void *arg) {
    OSMesg mesg;
    OSThread *thread;

    osCreateMesgQueue(&HuCrashMesgQ, &HuCrashMesgBuf, 1);
    osSetEventMesg(OS_EVENT_FAULT, &HuCrashMesgQ, (OSMesg)0x10);
    while (TRUE) {
        do {
            osRecvMesg(&HuCrashMesgQ, &mesg, OS_MESG_BLOCK);
            thread = __osGetCurrFaultedThread();
        } while (thread == NULL);
        HuCrashScreenDraw(thread);
    }
}

// Starts the thread that waits for crashes.
void HuCrashInit(void) {
    osCreateThread(&HuCrashThread, 5, HuCrashThreadProc, NULL, HuCrashThreadStack, 190);
    osStartThread(&HuCrashThread);
}
