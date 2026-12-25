/*
 * The save memory (EEPROM). Every access runs on the SI thread of 7E850.c.
 *
 * Mario Party 3: src/eeprom.c.
 */
#include "common.h"
#include "engine/siman.h"
#include "game/save.h"

/// An EEPROM transfer, handed to the SI thread.
typedef struct EepRequest {
    /* 0x00 */ u16 addr;
    /* 0x04 */ u8 *data;
    /* 0x08 */ u16 size;
} EepRequest;

extern u8 HuEepromHeader[]; // start of a valid EEPROM: "HUDSON"
extern u8 HuEepromBuf[]; // copy of the whole EEPROM

// Reads the save memory (a 4 kbit EEPROM). If the signature is missing, clears everything, writes a new one and reports that through isNew. Returns 0 if that worked. Mario Party 3: _InitEeprom
s32 GetEepType(s8 **isNew) {
    s16 eepromProbeResult;
    s32 newF;
    s16 i;

    newF = 0;
    eepromProbeResult = osEepromProbe(&siEventMesgQ);
    if ((eepromProbeResult) == 0) {
        for (i = 0; i < 4; i++) {
            eepromProbeResult = osEepromProbe(&siEventMesgQ);
            if (eepromProbeResult != 0) {
                break;
            }
        }

        if (i == 4) {
            return EEPROM_TYPE_4K;
        }
    }

    ASSERT(eepromProbeResult == EEPROM_TYPE_4K);

    if (osEepromLongRead(&siEventMesgQ, 0, HuEepromBuf, (EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE)) != 0) {
        return EEPROM_TYPE_16K;
    }

    i = 1;
    if (HuEepromHeader[i] != 0) {
        while (1) {
            if (HuEepromBuf[i] != HuEepromHeader[i]) {
                newF = 1;
                //Write "HUDSON\0\0" header
                for (i = 0; i < 8; i++) {
                    HuEepromBuf[i] = HuEepromHeader[i];
                }

                for (i = 8; i < EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE; i++) {
                    HuEepromBuf[i] = 0;
                }

                if (osEepromLongWrite(&siEventMesgQ, 1, &HuEepromBuf[EEPROM_BLOCK_SIZE], 0x1F8) != 0) {
                    return EEPROM_TYPE_16K;
                }
                if (osEepromLongWrite(&siEventMesgQ, 0, HuEepromBuf, 8) == 0) {
                    **isNew = newF;
                    return 0;
                }
                return EEPROM_TYPE_16K;
            }      
            i++;
            if (HuEepromHeader[i] == 0) {
                break;
            }
        }
    }
    **isNew = newF;
    return 0;
}

// Ask the SI thread to run _InitEeprom and return its result.
s32 InitEeprom(s8 *isNew) {
    HuSiMessage msg;
    s8 *isNewPtr = isNew;

    return RequestSIFunction(&msg, &GetEepType, &isNewPtr, SI_WAIT_BLOCK);
}

// Copies the data into the buffer and writes the 8 byte blocks it touches. Returns 2 on failure, also for the signature in the first block.
s32 _WriteEeprom(EepRequest *req) {
    u8 eepromBlockCount;
    s16 i;
    s32 alignmentOffset;
    s32 startOffset;

    if (req->addr >= 8) {
        for (i = 0; i < req->size; i++) {
            if (req->addr + i >= (EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE)) {
                break;
            }
            HuEepromBuf[req->addr + i] = req->data[i];
        }
        
        eepromBlockCount = (req->addr / EEPROM_BLOCK_SIZE);
        alignmentOffset = req->addr & 7;
        startOffset = (req->size + alignmentOffset + 7) & 0xFFF8;
        return (osEepromLongWrite(&siEventMesgQ, eepromBlockCount, &HuEepromBuf[eepromBlockCount * EEPROM_BLOCK_SIZE], startOffset) != 0) * 2;
    }
    return 2;
}

// Asks the SI thread to write to the saved data. The first 8 bytes of the EEPROM are skipped.
void WriteEepromData(u16 addr, void *data, s16 size) {
    HuSiMessage msg;
    EepRequest req;

    req.addr = addr + 8;
    req.data = data;
    req.size = size;

    RequestSIFunction(&msg, _WriteEeprom, &req, SI_WAIT_BLOCK);
}

// Reads the whole EEPROM into the buffer and copies the wanted range from there. Returns 2 on failure.
s32 _ReadEeprom(EepRequest *req) {
    if (osEepromLongRead(&siEventMesgQ, 0, HuEepromBuf, (EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE)) != 0) {
        return 2;
    }
    bcopy(&HuEepromBuf[req->addr], req->data, req->size);
    return 0;
}

// Asks the SI thread to read from the saved data. The first 8 bytes of the EEPROM are skipped.
s32 ReadEepromData(u16 addr, void *data, s16 size) {
    HuSiMessage msg;
    EepRequest req;

    req.addr = addr + 8;
    req.data = data;
    req.size = size;

    return RequestSIFunction(&msg, _ReadEeprom, &req, SI_WAIT_BLOCK);
}

// Overwrites the first block, so the next start treats the EEPROM as new.
s32 _DestroyEeprom(void) {
    return (osEepromWrite(&siEventMesgQ, 0, &HuEepromHeader[1]) != 0) * 2;
}

// Asks the SI thread to run _DestroyEeprom.
s32 DestroyEeprom(void *unused) {
    HuSiMessage msg;

    return RequestSIFunction(&msg, _DestroyEeprom, NULL, SI_WAIT_BLOCK);
}

// 16 bit sum of size bytes of the buffer. Mario Party 3: CalcChecksumEeprom
u16 GetSaveFileChecksum(u16 checksumAddrOffset, u16 size) {
    u16 checksumTotal;

    checksumTotal = 0;
    checksumAddrOffset += EEPROM_BLOCK_SIZE;

    while (size--) {
        checksumTotal += HuEepromBuf[checksumAddrOffset++];
        if ((checksumAddrOffset) >= (EEPROM_MAXBLOCKS * EEPROM_BLOCK_SIZE)) {
            break;
        }
    }
    return checksumTotal;
}
