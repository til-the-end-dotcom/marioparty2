#include "common.h"
#include "engine/graphics.h"
#include "types.h"

typedef struct {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    char unk06[2];
    f32 unk08;
    f32 unk0C;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
} HmfData_UnkBC;

typedef struct {
    char unk00[0x1C];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    char unk22[2];
    f32 unk24;
    s16 *unk28;
    s16 *unk2C;
    u8 *unk30;
} HmfDispData;

typedef struct {
    char unk00[0x1C];
    s16 unk1C;
    char unk1E[2];
    s32 unk20;
    s32 unk24;
    s32 unk28;
} HmfMapData;

typedef struct {
    s16 unk00;
    char unk02[2];
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    u8 unk4C;
    u8 unk4D;
    u8 unk4E;
    char unk4F[1];
    void *unk50;
    void *unk54;
    char unk58[0x40];
} HmfMotionData;

typedef struct {
    s16 unk00;
    s16 unk02;
    s16 *unk04;
} HmfMtnData;

typedef struct {
    u8 unk00;
    char unk01[0x32];
    u8 unk33;
} HmfObjectLinkData;

typedef struct {
    u8 unk00;
    s8 unk01;
    u8 unk02;
    u8 unk03;
    u8 unk04;
    u8 unk05;
    u8 unk06;
    s8 unk07;
    u8 unk08;
    u8 unk09;
    u8 unk0A;
    char unk0B[1];
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    char unk12[0xA];
    u8 unk1C;
    char unk1D[3];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    char unk2C[0x16];
    s16 unk42[3];
    s16 unk48[3];
    char unk4E[2];
    s32 unk50;
    HmfObjectLinkData *unk54;
    void *unk58;
    char unk5C[0xC];
} HmfObjectData;

typedef struct {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    char unk06[2];
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    u8 unk44;
    u8 unk45;
    char unk46[2];
    void *unk48;
    char unk4C[0x40];
} HmfSkeletonData;

typedef struct {
    u8 unk00;
    s8 unk01;
    char unk02[8];
    u8 unk0A;
    s8 unk0B;
    s8 unk0C;
    char unk0D[1];
    s16 unk0E;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    char unk18[4];
    u16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    char unk28[4];
    u8 *unk2C;
    u8 *unk30;
    u8 *unk34;
    u8 *unk38;
    HmfModelData_Unk64_Unk3C_Struct *unk3C;
    void *unk40;
    Vtx *unk44[3];
    void *unk50;
    u8 *unk54;
    void *unk58;
    void *unk5C;
    HmfObjectData *unk60;
    s16 unk64;
    char unk66[2];
    HmfSkeletonData *unk68;
    char unk6C[0x14];
    HmfMotionData *unk80;
    HmfData_Unk84_Entry *unk84;
    HmfData_Unk88_Entry *unk88;
    HmfModelData_Unk64_Unk8C_Struct *unk8C;
    HmfModelData_Unk64_Unk8C_Struct *unk90;
    HmfModelData_Unk64_Unk8C_Struct *unk94;
    HmfModelData_Unk64_Unk98_Struct *unk98;
    void *unk9C;
    s32 unkA0;
    f32 unkA4;
    f32 unkA8;
    f32 unkAC;
    void *unkB0;
    HmfDispData *unkB4;
    HmfMtnData *unkB8;
    HmfData_UnkBC *unkBC;
    void *unkC0;
    HmfMapData *unkC4;
    s32 unkC8;
    void *unkCC;
    HmfData_UnkD0 *unkD0;
    void (*unkD4)(f32 *, f32, f32, f32);
    void (*unkD8)(f32 *, f32, f32, f32);
} HmfLoadData;

extern void *D_800F9298_F9E98;
extern u16 D_800DEF5C_DFB5C;
extern void **D_800DEF58_DFB58;
extern u16 D_800DEF5E_DFB5E;
extern u64 *D_800FC730_FD330;
extern u64 *D_800FC98C_FD58C;
extern u64 *D_800F8430_F9030;
extern u64 *D_800FA638_FB238;
extern s32 *D_800FCE7C_FDA7C;
extern u8 *D_800DEF90_DFB90;
extern s16 D_800C9B74_CA774;
extern u8 *D_800DEF70_DFB70;
extern u64 D_800B8590_B9190[];
extern u64 D_800B8660_B9260[];

void func_8002FB6C_3076C(void);
void func_800286FC_292FC(void** arg0, u16 arg1);
void func_8001D114_1DD14(void**, u16, u16);
void func_8001D178_1DD78(s32*);
void func_8001D184_1DD84(u32 arg0);
u8 *func_8001EA88_1F688(s32, void *, void *);
void *func_8001EB18_1F718(void *);
s16 func_8001F380_1FF80(HmfLoadData *, void *, s16);
void func_8001FBE0_207E0(HmfLoadData *, void *, s16);
void func_8001FFCC_20BCC(HmfLoadData *);
void func_80025884_26484(f32 *, f32, f32, f32);
void func_800261CC_26DCC(f32 *, f32, f32, f32);
void func_800264D8_270D8(f32 *, f32, f32, f32);
void func_800B2060_B2C60(f32 *, f32, f32, f32);

extern u32 D_800DEF60_DFB60;
extern s32 D_800F8C44_F9844;
extern OSMesgQueue D_800F8F68_F9B68;
extern u32 D_800FDC6C_FE86C;
extern void *D_800F8418_F9018;
extern OSMesgQueue D_800DEF20_DFB20;
extern OSMesgQueue D_800DEE08_DFA08;
extern s16 D_800F8F60_F9B60;
extern Gfx D_800F8F30_F9B30[];
extern void *D_800FDC68_FE868;
extern swapChainTaskQueue D_800DEDC0_DF9C0;
extern graphicsMessage D_800F8720_F9320[0x40];
extern s16 D_800F842A_F902A;

void *func_8001CC50_1D850(void);
void func_8007C218_7CE18();
void func_8007C244_7CE44();
graphicsMessage *func_8001D000_1DC00(void);

extern void *D_800DEF38_DFB38;
extern void *D_800DEE20_DFA20;
extern u8 D_800DB5C0_DC1C0[];
extern OSThread D_800F9058_F9C58;

INCLUDE_ASM("asm/nonmatchings/1D0B0", func_8001C4B0_1D0B0);

void func_8001C81C_1D41C(void) {
    while (TRUE) {
        HuPrcVSleep();
        func_8002FB6C_3076C();
        func_80020E70_21A70();
        func_800295D4_2A1D4(0x2000000, 0x3D0800);
        func_8007C668_7D268();
    }
}

void func_8001C868_1D468(void) {
    while (TRUE) {
        HuPrcVSleep();
        omMain();
    }
}

void func_8001C894_1D494(void) {
    while (TRUE) {
        HuPrcVSleep();
        rand8();
        espMain(); // esprite
        func_80021490_22090(2);
        func_800286FC_292FC(&D_800F9298_F9E98, 2); // hmfman
    }
}

INCLUDE_ASM("asm/nonmatchings/1D0B0", func_8001C8E0_1D4E0);

INCLUDE_ASM("asm/nonmatchings/1D0B0", func_8001CA48_1D648);

// Initialize the graphics swap chain
void func_8001CB00_1D700(void **arg1, s32 arg2, s32 arg3, u64 **arg4, s32 *arg5) {
    func_8001D114_1DD14(arg1, arg2, arg3);
    func_8001D13C_1DD3C(arg4);
    func_8001D178_1DD78(arg5);
    func_8001D184_1DD84(0);

    D_800DEDC0_DF9C0.mesgQueue.mtqueue = (OSThread *)&D_800DEF20_DFB20;
    D_800DEDC0_DF9C0.task.t.type = 1;
    D_800DEDC0_DF9C0.task.t.flags = 2;
    D_800DEDC0_DF9C0.task.t.ucode_boot = (u64 *)D_800B8590_B9190;
    D_800DEDC0_DF9C0.task.t.ucode_boot_size = (u32)D_800B8660_B9260 - (u32)D_800B8590_B9190;
    D_800DEDC0_DF9C0.task.t.ucode_size = 0x1000;
    D_800DEDC0_DF9C0.task.t.ucode_data_size = 0x800;
    D_800DEDC0_DF9C0.task.t.dram_stack_size = 0x400;
    D_800DEDC0_DF9C0.task.t.data_ptr = (u64 *)&D_800F8F30_F9B30;
    D_800DEDC0_DF9C0.task.t.data_size = 2;
    D_800DEDC0_DF9C0.task.t.yield_data_size = 0xC00;

    D_800F8F60_F9B60 = 0;
    D_800F842A_F902A = 0;
    D_800F8C44_F9844 = 0;
    D_800FDC68_FE868 = 0;
    D_800F8418_F9018 = 0;
    osCreateMesgQueue(&D_800DEE08_DFA08, &D_800DEE20_DFA20, 0x40);
    osCreateMesgQueue(&D_800DEF20_DFB20, &D_800DEF38_DFB38, 8);
    osCreateThread(&D_800F9058_F9C58, 0x10, &func_8001CCDC_1D8DC, NULL, &D_800DB5C0_DC1C0, 0x64);
    osStartThread(&D_800F9058_F9C58);
}

/* Retrieve available frame buffer (triple buffering?) */
void *func_8001CC50_1D850(void) {
    void *current;
    void *next;
    void *fBuffer;
    s16 i;

    current = osViGetCurrentFramebuffer();
    next = func_800A6A70_A7670();

    for (i = 0; i < D_800DEF5C_DFB5C; i++) {
        fBuffer = D_800DEF58_DFB58[i];
        if (fBuffer != current) {
            if (fBuffer != next) {
                return fBuffer;
            }
        }
    }
    return NULL;
}

/* Swap Chain Loop */
void func_8001CCDC_1D8DC(void *arg0) {
    SchedClient sp10;
    OSMesgQueue mesgQueue;
    unkGraphicsMessage2 sp38;
    SchedClient sp58;
    OSMesgQueue mesgQueue2;
    unkGraphicsMessage2 sp68;
    graphicsMessage *recvdMesg;
    void *pAvailableFrameBuffer;
    s32 var_s4;
    u32 i;

    swapChainTaskQueue *pSwapChain;
    OSTask *pTask;

    recvdMesg = NULL;
    pSwapChain = &D_800DEDC0_DF9C0;
    pTask = &D_800DEDC0_DF9C0.task;
    var_s4 = 0;

    osCreateMesgQueue(&mesgQueue, (OSMesg *)&sp38, 8);
    func_8007E4D4_7F0D4(&sp10, &mesgQueue, 1);
    osCreateMesgQueue(&mesgQueue2, (OSMesg *)&sp68, 8);
    func_8007E4D4_7F0D4(&sp58, &mesgQueue2, 2);

    while (TRUE) {
        do {
        recvmesg:
            osRecvMesg(&mesgQueue, NULL, 1);
            if (osRecvMesg(&mesgQueue2, NULL, 0) == 0) {
                while (TRUE)
                    ;
            } // Infinite loop?
            if ((D_800FDC6C_FE86C - var_s4) < D_800DEF60_DFB60) {
                goto recvmesg;
            }

            var_s4 = D_800FDC6C_FE86C;
            func_8007C218_7CE18();
            pAvailableFrameBuffer = func_8001CC50_1D850();
        } while (pAvailableFrameBuffer == NULL);

        D_800F8418_F9018 = D_800FDC68_FE868;
        D_800FDC68_FE868 = pAvailableFrameBuffer;

        /* Need redundant do for regalloc? */
        do {
            do {

                osRecvMesg(&D_800DEE08_DFA08, (OSMesg)&recvdMesg, 1);
                if (osRecvMesg(&mesgQueue2, NULL, 0) == 0) {
                    while (TRUE)
                        ;
                } else {
                    u32 intMask;
                    Gfx *dl = D_800F8F30_F9B30;
                    gSPSegment(dl++, D_800DEF5E_DFB5E, pAvailableFrameBuffer);
                    gSPBranchList(dl++, recvdMesg->unk00);
                    pSwapChain->mesgQueue.fullqueue = (void *)recvdMesg->unk08;
                    pTask->t.dram_stack = D_800FC730_FD330;
                    pTask->t.output_buff = D_800FC98C_FD58C;
                    pTask->t.output_buff_size = D_800F8430_F9030;
                    pTask->t.yield_data_ptr = D_800FA638_FB238;
                    pTask->t.ucode = (u64 *)*((recvdMesg->unk04 * 2) + D_800FCE7C_FDA7C);            // offset     (data pairs?)
                    pTask->t.ucode_data = (u64 *)*(((recvdMesg->unk04 * 2) | 1) + D_800FCE7C_FDA7C); // offset + 1

                    osSendMesg(&D_800F8F68_F9B68, (OSMesg)pSwapChain, 1);
                    osRecvMesg(&D_800DEF20_DFB20, NULL, 1);

                    intMask = osSetIntMask(1);
                    D_800F8F60_F9B60 -= 1;
                    osSetIntMask(intMask);

                    if (recvdMesg->unk0C != NULL) {
                        osSendMesg(recvdMesg->unk0C, (OSMesg)recvdMesg->unk10, 1);
                    }
                }

            } while (!(recvdMesg->unk08 & 1));
        } while (FALSE);

        for (i = 1; i < D_800DEF60_DFB60; i++) {
            osRecvMesg(&mesgQueue, NULL, 1);
        }

        osViSwapBuffer(pAvailableFrameBuffer);
        if (D_800F8C44_F9844 == 0) {
            if (osRecvMesg(&mesgQueue2, NULL, 0) == 0) {
                while (TRUE)
                    ;
            }
            osViSetYScale(1.0f);
            osViBlack(0);
        }
        D_800F8C44_F9844++;
        func_8007C244_7CE44(); // empty function
    }
}

/* Retrieve graphics OSMesg from ring buffer */
graphicsMessage *func_8001D000_1DC00(void) {
    if (D_800F842A_F902A >= 0x40) {
        D_800F842A_F902A = 0;
    }
    return &D_800F8720_F9320[D_800F842A_F902A++];
}

/* Send graphics OSMesg */
u8 func_8001D054_1DC54(s32 arg0, u16 arg1, s32 arg2, OSMesgQueue *arg3, s32 arg4) {
    graphicsMessage *mesg;
    u32 intMask;

    if (D_800F8F60_F9B60 >= 0x40) {
        return FALSE;
    }

    intMask = osSetIntMask(1);
    D_800F8F60_F9B60++;
    osSetIntMask(intMask);
    mesg = func_8001D000_1DC00();

    /* Initialize message. */
    mesg->unk00 = arg0;
    mesg->unk04 = arg1;
    mesg->unk08 = arg2;
    mesg->unk0C = arg3;
    mesg->unk10 = arg4;

    osSendMesg(&D_800DEE08_DFA08, mesg, 1);
    return TRUE;
}

/* Init graphics frame buffer pool */
void func_8001D114_1DD14(void **pool, u16 size, u16 segment) {
    D_800DEF58_DFB58 = pool;
    D_800DEF5C_DFB5C = size;
    D_800DEF5E_DFB5E = segment;
}

/* Reset frame buffer pool size. (Switch between double and triple buffering) */
void func_8001D130_1DD30(u16 size) {
    D_800DEF5C_DFB5C = size;
}

/* Initialize gThreadStacks */
void func_8001D13C_1DD3C(u64 **threadStacks) {
    D_800FC730_FD330 = *threadStacks++;
    D_800FC98C_FD58C = *threadStacks++;
    D_800F8430_F9030 = *threadStacks++;
    D_800FA638_FB238 = *threadStacks;
}

/* Set pointer to swapchain task's ucode addresses */
void func_8001D178_1DD78(s32 *uCodeAdresses) {
    D_800FCE7C_FDA7C = uCodeAdresses;
}

void func_8001D184_1DD84(u32 arg0) {
    D_800DEF60_DFB60 = arg0;
}

INCLUDE_ASM("asm/nonmatchings/1D0B0", func_8001D190_1DD90);

INCLUDE_ASM("asm/nonmatchings/1D0B0", func_8001D9D4_1E5D4);

INCLUDE_ASM("asm/nonmatchings/1D0B0", func_8001DA90_1E690);

INCLUDE_ASM("asm/nonmatchings/1D0B0", func_8001DE08_1EA08);

INCLUDE_ASM("asm/nonmatchings/1D0B0", func_8001DF00_1EB00);

INCLUDE_ASM("asm/nonmatchings/1D0B0", func_8001E108_1ED08);

INCLUDE_ASM("asm/nonmatchings/1D0B0", func_8001E57C_1F17C);

INCLUDE_ASM("asm/nonmatchings/1D0B0", func_8001E78C_1F38C);

u8 *func_8001EA88_1F688(s32 tag, void *start, void *end) {
    u8 *cur;
    u8 *endPtr;
    s32 value;

    cur = start;
    endPtr = end;
    if (cur < endPtr) {
        do {
            value = cur[0];
            value <<= 0x18;
            value += cur[1] << 0x10;
            value += cur[2] << 8;
            value += cur[3];
            if (tag == value) {
                return cur;
            }
            cur += 4;
            value = cur[0];
            value <<= 0x18;
            value += cur[1] << 0x10;
            value += cur[2] << 8;
            value += cur[3];
            value += 4;
            cur += value;
            cur += (u32)cur & 1;
        } while (cur < endPtr);
    }
    return NULL;
}

void *func_8001EB18_1F718(void *arg0) {
    u8 *data;
    s32 value;

    data = arg0;
    value = data[1] << 0x10;
    value += data[2] << 8;
    value += data[3];
    value += 4;
    data += value;
    return data + ((u32)data & 1);
}

INCLUDE_ASM("asm/nonmatchings/1D0B0", func_8001EB48_1F748);

INCLUDE_ASM("asm/nonmatchings/1D0B0", func_8001EF00_1FB00);

INCLUDE_ASM("asm/nonmatchings/1D0B0", func_8001F1B8_1FDB8);

s16 func_8001F380_1FF80(HmfLoadData *hmf, void *arg1, s16 index) {
    u8 *data;
    u8 *src;
    u8 *dst;
    s16 sum;
    s16 i;
    s16 j;
    s16 len;

    data = D_800DEF90_DFB90;
    sum = data[8];
    sum = (sum << 8) + data[9];
    if (sum == 0) {
        ((u8 *)arg1)[0] = 0;
        return 0;
    }
    data += 0xA;
    src = data + sum;
    for (i = 0; i < index; i++) {
        src += data[0];
        data++;
    }
    len = data[0];
    dst = arg1;
    i = 0;
    sum = 0;
    j = 0;
    for (; i < len; i++) {
        if (j >= 0x1B) {
            *dst = 0;
            return sum;
        }
        if (src[0] == 0x2F) {
            dst = arg1;
            sum = 0;
            j = 0;
            src++;
        } else {
            *dst = src[0];
            src++;
            sum += (j + 1) * *dst;
            dst++;
            j++;
        }
    }
    *dst = 0;
    return sum;
}

s16 func_8001F4AC_200AC(u8 *arg0) {
    s32 sum = 0;
    s16 i = 1;
    u8 c = arg0[0];

    while (c != 0 && i < 28) {
        sum += i * c;
        arg0++;
        i++;
        c = arg0[0];
    }
    return sum;
}

INCLUDE_ASM("asm/nonmatchings/1D0B0", func_8001F50C_2010C);

INCLUDE_ASM("asm/nonmatchings/1D0B0", func_8001F8C0_204C0);

void func_8001FBE0_207E0(HmfLoadData *hmf, void *arg1, s16 index) {
    u8 *data;
    HmfMapData *entry;
    s32 value;

    data = arg1;
    entry = &hmf->unkC4[index];
    value = ((data[0] << 0x18) + (data[1] << 0x10)) + (data[2] << 8);
    entry->unk20 = value + data[3];
    value = 0x10;
    value = ((data[4] << 0x18) + (data[5] << value)) + (data[6] << 8);
    entry->unk24 = value + data[7];
    value = ((data[8] << 0x18) + (data[9] << 0x10)) + (data[10] << 8);
    entry->unk28 = value + data[11];
}

INCLUDE_ASM("asm/nonmatchings/1D0B0", func_8001FC8C_2088C);

void func_8001FFCC_20BCC(HmfLoadData *hmf) {
    u8 *data;
    s32 value;

    data = D_800DEF70_DFB70;
    value = data[0xC];
    value <<= 0x18;
    value += data[0xD] << 0x10;
    value += data[0xE] << 8;
    value += data[0xF];
    if (value & 2) {
        D_800C9B74_CA774 = 1;
    } else {
        D_800C9B74_CA774 = 0;
    }
    if (D_800DEF70_DFB70[0x1C] == 0x45) {
        hmf->unkD4 = func_80025884_26484;
        hmf->unkD8 = func_800B2060_B2C60;
    } else {
        hmf->unkD4 = func_800261CC_26DCC;
        hmf->unkD8 = func_800264D8_270D8;
    }
}
