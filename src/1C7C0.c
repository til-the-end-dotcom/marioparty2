#include "common.h"

extern s32 D_800F8F5C_F9B5C;
extern OSThread D_800F9058_F9C58;
extern u16 D_800FA5D0_FB1D0;
extern OSMesgQueue D_800D8BF0_D97F0;
extern OSMesg D_800D8C08_D9808;
extern OSThread D_800D8C10_D9810;
extern u64 D_800D91C0_D9DC0[];
extern u16 D_800BF880_C0480[];
OSThread *func_8009CCB0_9D8B0(void);
void func_8001C160_1CD60(char *str, s16 x, s16 y);
void func_8001C270_1CE70(char *str, u16 *frameBuffer, s16 x, s16 y, s16 isWhite);
void func_8001C320_1CF20(s16 c, u16 *frameBuffer, s16 x, s16 y, s16 isWhite);

// Shows the registers of a thread that has crashed.

void func_8001BBC0_1C7C0(OSThread *thread) {
    char str[128];
    char reg1[128];
    char reg2[128];
    char reg3[128];

    osDestroyThread(&D_800F9058_F9C58);
    sprintf(str, "Fault in thread %d:", thread->id);
    func_8001C160_1CD60(str, 20, 16);
    sprintf(str, "epc\t\t0x%08x", thread->context.pc);
    func_8001C160_1CD60(str, 20, 24);
    sprintf(reg1, "%016llx", thread->context.at);
    sprintf(reg2, "%016llx", thread->context.v0);
    sprintf(reg3, "%016llx", thread->context.v1);
    sprintf(str, "at %s v0 %s v1 %s", reg1 + 8, reg2 + 8, reg3 + 8);
    func_8001C160_1CD60(str, 20, 32);
    sprintf(reg1, "%016llx", thread->context.a0);
    sprintf(reg2, "%016llx", thread->context.a1);
    sprintf(reg3, "%016llx", thread->context.a2);
    sprintf(str, "a0 %s a1 %s a2 %s", reg1 + 8, reg2 + 8, reg3 + 8);
    func_8001C160_1CD60(str, 20, 40);
    sprintf(reg1, "%016llx", thread->context.a3);
    sprintf(reg2, "%016llx", thread->context.t0);
    sprintf(reg3, "%016llx", thread->context.t1);
    sprintf(str, "a3 %s t0 %s t1 %s", reg1 + 8, reg2 + 8, reg3 + 8);
    func_8001C160_1CD60(str, 20, 48);
    sprintf(reg1, "%016llx", thread->context.t2);
    sprintf(reg2, "%016llx", thread->context.t3);
    sprintf(reg3, "%016llx", thread->context.t4);
    sprintf(str, "t2 %s t3 %s t4 %s", reg1 + 8, reg2 + 8, reg3 + 8);
    func_8001C160_1CD60(str, 20, 56);
    sprintf(reg1, "%016llx", thread->context.t5);
    sprintf(reg2, "%016llx", thread->context.t6);
    sprintf(reg3, "%016llx", thread->context.t7);
    sprintf(str, "t5 %s t6 %s t7 %s", reg1 + 8, reg2 + 8, reg3 + 8);
    func_8001C160_1CD60(str, 20, 64);
    sprintf(reg1, "%016llx", thread->context.s0);
    sprintf(reg2, "%016llx", thread->context.s1);
    sprintf(reg3, "%016llx", thread->context.s2);
    sprintf(str, "s0 %s s1 %s s2 %s", reg1 + 8, reg2 + 8, reg3 + 8);
    func_8001C160_1CD60(str, 20, 72);
    sprintf(reg1, "%016llx", thread->context.s3);
    sprintf(reg2, "%016llx", thread->context.s4);
    sprintf(reg3, "%016llx", thread->context.s5);
    sprintf(str, "s3 %s s4 %s s5 %s", reg1 + 8, reg2 + 8, reg3 + 8);
    func_8001C160_1CD60(str, 20, 80);
    sprintf(reg1, "%016llx", thread->context.s6);
    sprintf(reg2, "%016llx", thread->context.s7);
    sprintf(reg3, "%016llx", thread->context.t8);
    sprintf(str, "s6 %s s7 %s t8 %s", reg1 + 8, reg2 + 8, reg3 + 8);
    func_8001C160_1CD60(str, 20, 88);
    sprintf(reg1, "%016llx", thread->context.t9);
    sprintf(reg2, "%016llx", thread->context.gp);
    sprintf(reg3, "%016llx", thread->context.sp);
    sprintf(str, "t9 %s gp %s sp %s", reg1 + 8, reg2 + 8, reg3 + 8);
    func_8001C160_1CD60(str, 20, 96);
    sprintf(reg1, "%016llx", thread->context.s8);
    sprintf(reg2, "%016llx", thread->context.ra);
    sprintf(str, "s8 %s ra %s", reg1 + 8, reg2 + 8);
    func_8001C160_1CD60(str, 20, 104);
    sprintf(str, "eDataNo %03d Phase %02x", D_800FA63C_FB23C, D_800FA5D0_FB1D0);
    func_8001C160_1CD60(str, 20, 120);
    sprintf(str, "Prog %08x", D_800F8F5C_F9B5C);
    func_8001C160_1CD60(str, 20, 128);
    osViSetYScale(1.0f);
    osViBlack(FALSE);
    while (TRUE) {
    }
}

void func_8001C160_1CD60(char *str, s16 x, s16 y) {
    func_8001C270_1CE70(str, (u16 *)0x80360000, x + 1, y + 1, FALSE);
    func_8001C270_1CE70(str, (u16 *)0x80385800, x + 1, y + 1, FALSE);
    func_8001C270_1CE70(str, (u16 *)0x803AB000, x + 1, y + 1, FALSE);
    func_8001C270_1CE70(str, (u16 *)0x80360000, x, y, TRUE);
    func_8001C270_1CE70(str, (u16 *)0x80385800, x, y, TRUE);
    func_8001C270_1CE70(str, (u16 *)0x803AB000, x, y, TRUE);
}

void func_8001C270_1CE70(char *str, u16 *frameBuffer, s16 x, s16 y, s16 isWhite) {
    s16 curX = x;

    osWritebackDCacheAll();
    while (*str != 0) {
        func_8001C320_1CF20(*str, frameBuffer, curX, y, isWhite);
        str++;
        curX += 8;
    }
    osWritebackDCacheAll();
}

void func_8001C320_1CF20(s16 c, u16 *frameBuffer, s16 x, s16 y, s16 isWhite) {
    s16 *pixel;
    s16 dot = 0;
    s16 row;
    s16 col;

    for (row = 0; row < 8; row++) {
        pixel = (s16 *)frameBuffer + (y + row) * 320 + x;
        for (col = 0; col < 8; col++) {
            if (D_800BF880_C0480[c * 64 + dot] != 0) {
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

void func_8001C3E8_1CFE8(void *arg) {
    OSMesg mesg;
    OSThread *thread;

    osCreateMesgQueue(&D_800D8BF0_D97F0, &D_800D8C08_D9808, 1);
    osSetEventMesg(OS_EVENT_FAULT, &D_800D8BF0_D97F0, (OSMesg)0x10);
    while (TRUE) {
        do {
            osRecvMesg(&D_800D8BF0_D97F0, &mesg, OS_MESG_BLOCK);
            thread = func_8009CCB0_9D8B0();
        } while (thread == NULL);
        func_8001BBC0_1C7C0(thread);
    }
}

void func_8001C45C_1D05C(void) {
    osCreateThread(&D_800D8C10_D9810, 5, func_8001C3E8_1CFE8, NULL, D_800D91C0_D9DC0, 190);
    osStartThread(&D_800D8C10_D9810);
}
