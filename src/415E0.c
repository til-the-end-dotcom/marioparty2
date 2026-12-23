#include "common.h"
#include "engine/sched.h"

extern void *D_800CB040_CBC40[3];

#define INTR_MESG_BUF_SIZE 256
#define OTHER_MESG_BUF_SIZE 8

extern u8 D_0041DD30[]; // ROM address of the main file system
extern u64 *D_800CB04C_CBC4C[4];
extern s32 D_800CB05C_CBC5C[];
extern s32 D_800CB0A0_CBCA0;
extern s32 D_800C9E60_CAA60;
extern s32 D_800FD848_FE448;
extern u32 D_800FDC6C_FE86C;
extern OSMesgQueue D_800F9298_F9E98;
extern OSMesgQueue D_800F92B8_F9EB8;

void func_80016F54_17B54(void);
void func_8001736C_17F6C(void);
void func_8001C4B0_1D0B0(void);
void func_8001CB00_1D700(void **, s32, s32, u64 **, s32 *);
void func_8001D184_1DD84(u32);
void func_80040CF8_418F8(s16 count);
void func_8007BDA0_7C9A0(s16, s16, s16, s16, u16);
void func_8007C184_7CD84(void);
void func_8007C1D0_7CDD0(void);
void func_8007C370_7CF70(void);
void func_8007E2A0_7EEA0(u8, u8);
void func_80088350_88F50(void);

void func_800409E0_415E0(void) {
    s32 lastTick;
    s32 done;
    SchedClient intrClient;
    OSMesg intrMesgBuf[INTR_MESG_BUF_SIZE];
    SchedClient otherClient;
    OSMesg otherMesgBuf[OTHER_MESG_BUF_SIZE];
    OSMesg msg;

    lastTick = 0;
    done = FALSE;

    HuMemHeapInitPerm((void *)0x80140000, 0x1A0000);
    HuMemHeapInitTemp((void *)0x80128000, 0x18000);

    if (osTvType == OS_TV_NTSC) {
        func_8007E2A0_7EEA0(2, 1);
    } else {
        func_8007E2A0_7EEA0(0x1E, 1);
    }

    func_80040CF8_418F8(3);
    if (osTvType == OS_TV_PAL) {
        while (TRUE) {}
    }

    D_800F92B2_F9EB2 = 3;
    func_8001CB00_1D700(D_800CB040_CBC40, 3, 2, D_800CB04C_CBC4C, D_800CB05C_CBC5C);
    func_8007BDA0_7C9A0(0, 0x20, 0xD2, 0x20, 0xD4);
    func_8007EA50_7F650();
    func_800169AC_175AC(4, 1);
    func_80088350_88F50();
    func_800172F0_17EF0();
    func_8007C370_7CF70();
    DataInit(D_0041DD30);
    HuPrcInit();

    osCreateMesgQueue(&D_800F9298_F9E98, intrMesgBuf, INTR_MESG_BUF_SIZE);
    func_8007E4D4_7F0D4(&intrClient, &D_800F9298_F9E98, 1);
    osCreateMesgQueue(&D_800F92B8_F9EB8, otherMesgBuf, OTHER_MESG_BUF_SIZE);
    func_8007E4D4_7F0D4(&otherClient, &D_800F92B8_F9EB8, 2);

    func_80016F54_17B54();
    osViSetSpecialFeatures(OS_VI_GAMMA_OFF);
    func_8001D184_1DD84(2);
    HuPrcCreate(func_8001C4B0_1D0B0, 1, 0, 0);

    while (!done) {
        if (osRecvMesg(&D_800F92B8_F9EB8, &msg, OS_MESG_NOBLOCK) != -1) {
            done = TRUE;
            break;
        }

        osRecvMesg(&D_800F9298_F9E98, &msg, OS_MESG_BLOCK);
        switch ((s32)msg) {
            case 1: {
                s32 count;
                s16 profile;

                func_8007C184_7CD84();
                profile = func_8007C058_7CC58(0xC8, 0, 0);
                if (D_800FDC6C_FE86C - lastTick >= 2) {
                    lastTick = D_800FDC6C_FE86C;
                    if (D_800CB0A0_CBCA0 < D_800F92B2_F9EB2) {
                        func_80016F54_17B54();
                        func_8001736C_17F6C();
                        count = D_800C9E60_CAA60;
                        HuPrcCall(1);
                        if (count != D_800C9E60_CAA60) {
                            D_800CB0A0_CBCA0++;
                        }
                        func_8007C094_7CC94(profile);
                        func_8007C1D0_7CDD0();
                    }
                }
                break;
            }

            case 777:
                D_800CB0A0_CBCA0--;
                D_800FD848_FE448++;
                break;

            case 2:
                done = TRUE;
                break;
        }
    }

    while (TRUE) {}
}

void func_80040CF8_418F8(s16 count) {
    s16 i = 0;
    for (i = 0; i < count; i++) {
        func_800B0EF0_B1AF0(*(&D_800CB040_CBC40[i]), 0, 0x25800); // sizeof(gZBuffer) ?
    }
}
