#include "common.h"

extern u8 D_800D81F0_D8DF0[1024];
extern u8 D_800D85F0_D91F0[1024];

void func_80017BC0_187C0(DecodeStruct* decode);
s32 dmaRead(u32 src, u8 *dest, s32 size);
void func_80017C5C_1885C(DecodeStruct* decode);
void func_80017ECC_18ACC(DecodeStruct* decode);
void func_80018378_18F78(DecodeStruct* decode);
void func_800187F4_193F4(DecodeStruct* decode);

// window

void func_80017BC0_187C0(DecodeStruct *decode) {
    s32 copyLen;

    while (decode->len) {
        if (decode->len < 1024) {
            copyLen = (decode->len + 1) & ~1;
            decode->len = 0;
        } else {
            copyLen = 1024;
            decode->len -= 1024;
        }
        dmaRead(decode->src, decode->dest, copyLen);
        decode->src += copyLen;
        decode->dest += copyLen;
    }
}

void func_80017C5C_1885C(DecodeStruct *decode) {
    u16 flag = 0;
    u16 windowPos = 958;
    s32 winTemp;
    s32 i;
    s32 byte1;
    s32 len;
    s32 copyVal;

    func_800A5530_A6130(&D_800D85F0_D91F0, 1024);

    while (decode->len) {
        flag = flag >> 1;
        if ((flag & 0x100) == 0) {
            if (decode->chunkLen >= 1024) {
                dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                decode->src += 1024;
                decode->chunkLen = 0;
            }
            byte1 = D_800D81F0_D8DF0[decode->chunkLen++];

            flag = 0xFF00 | (byte1 & 0xFF);
        }
        if ((flag & 0x1)) {
            u32 read_val;
            if (decode->chunkLen >= 1024) {
                dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                decode->src += 1024;
                decode->chunkLen = 0;
            }
            read_val = D_800D81F0_D8DF0[decode->chunkLen++];
            D_800D85F0_D91F0[windowPos++] = *(decode->dest++) = read_val;
            windowPos &= 0x3FF;
            decode->len--;
        } else {
            if (decode->chunkLen >= 1024) {
                dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                decode->src += 1024;
                decode->chunkLen = 0;
            }
            byte1 = D_800D81F0_D8DF0[decode->chunkLen++];

            if (decode->chunkLen >= 1024) {
                dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                decode->src += 1024;
                decode->chunkLen = 0;
            }
            len = D_800D81F0_D8DF0[decode->chunkLen++];

            byte1 = byte1 | ((len & 0xC0) << 2);
            len = 3 + (len & 0x3F);

            for (i = 0; i < len; i++) {
                {
                    winTemp = windowPos++;
                    *(decode->dest++) = (copyVal = D_800D85F0_D91F0[(byte1 + i) & 0x3FF]);
                    D_800D85F0_D91F0[winTemp] = copyVal;
                    windowPos &= 0x3FF;
                }
            }
            decode->len -= i;
        }
    }
}

void func_80017ECC_18ACC(DecodeStruct *decode) {
    s32 codeWordBitsRemaining;
    s32 curCodeWord;
    u8 *destOrig;

    // Advance past the first 4 bytes.
    if (decode->chunkLen >= 1024) {
        dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
        decode->src += 1024;
        decode->chunkLen = 0;
    }
    decode->chunkLen++;
    if (decode->chunkLen >= 1024) {
        dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
        decode->src += 1024;
        decode->chunkLen = 0;
    }
    decode->chunkLen++;
    if (decode->chunkLen >= 1024) {
        dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
        decode->src += 1024;
        decode->chunkLen = 0;
    }
    decode->chunkLen++;
    if (decode->chunkLen >= 1024) {
        dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
        decode->src += 1024;
        decode->chunkLen = 0;
    }
    decode->chunkLen++;

    codeWordBitsRemaining = 0;
    curCodeWord = 0;
    destOrig = decode->dest;

    while (decode->len != 0) {
        // Read a new code word.
        if (codeWordBitsRemaining == 0) {
            {
                u32 chunkByte1, chunkByte2, chunkByte3, chunkByte4;

                if (decode->chunkLen >= 1024) {
                    dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                    decode->src += 1024;
                    decode->chunkLen = 0;
                }
                chunkByte1 = D_800D81F0_D8DF0[decode->chunkLen++];

                if (decode->chunkLen >= 1024) {
                    dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                    decode->src += 1024;
                    decode->chunkLen = 0;
                }
                chunkByte2 = D_800D81F0_D8DF0[decode->chunkLen++];

                if (decode->chunkLen >= 1024) {
                    dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                    decode->src += 1024;
                    decode->chunkLen = 0;
                }
                chunkByte3 = D_800D81F0_D8DF0[decode->chunkLen++];

                if (decode->chunkLen >= 1024) {
                    dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                    decode->src += 1024;
                    decode->chunkLen = 0;
                }
                chunkByte4 = D_800D81F0_D8DF0[decode->chunkLen++];

                curCodeWord = (chunkByte1 << 24) + (chunkByte2 << 16) + (chunkByte3 << 8) + chunkByte4;
                codeWordBitsRemaining = 32;
            }
        }

        if (curCodeWord < 0) {
            {
                u32 nextByte;

                // Copy the next byte from the source to the destination.
                if (decode->chunkLen >= 1024) {
                    dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                    decode->src += 1024;
                    decode->chunkLen = 0;
                }
                nextByte = D_800D81F0_D8DF0[decode->chunkLen++];

                *(decode->dest++) = nextByte;
                decode->len--;
            }
        } else {
            {
                u32 back, back2, count;
                u16 back3;
                u8 *ptr;

                // Interpret the next two bytes as a distance to travel backwards and a
                // a length to read.
                if (decode->chunkLen >= 1024) {
                    dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                    decode->src += 1024;
                    decode->chunkLen = 0;
                }
                back = D_800D81F0_D8DF0[decode->chunkLen++];

                if (decode->chunkLen >= 1024) {
                    dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                    decode->src += 1024;
                    decode->chunkLen = 0;
                }
                back2 = D_800D81F0_D8DF0[decode->chunkLen++];

                back3 = (back << 8) + back2;
                count = (back << 8) >> 12;
                back3 &= 0xFFF;
                ptr = decode->dest - back3;
                if (count == 0) {
                    if (decode->chunkLen >= 1024) {
                        dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                        decode->src += 1024;
                        decode->chunkLen = 0;
                    }

                    count = 0x12;
                    count += D_800D81F0_D8DF0[decode->chunkLen++];
                } else {
                    count += 2;
                }
                decode->len -= count;

                while (count != 0) {
                    if (ptr - 1 < destOrig) {
                        *(decode->dest++) = 0;
                    } else {
                        *(decode->dest++) = *(ptr - 1);
                    }
                    count--;
                    ptr++;
                }
            }
        }

        curCodeWord <<= 1;
        codeWordBitsRemaining--;
    }
}

void func_80018378_18F78(DecodeStruct *decode) {
    s32 codeWordBitsRemaining;
    s32 curCodeWord;

    // Advance past the first 4 bytes.
    if (decode->chunkLen >= 1024) {
        dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
        decode->src += 1024;
        decode->chunkLen = 0;
    }
    decode->chunkLen++;
    if (decode->chunkLen >= 1024) {
        dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
        decode->src += 1024;
        decode->chunkLen = 0;
    }
    decode->chunkLen++;
    if (decode->chunkLen >= 1024) {
        dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
        decode->src += 1024;
        decode->chunkLen = 0;
    }
    decode->chunkLen++;
    if (decode->chunkLen >= 1024) {
        dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
        decode->src += 1024;
        decode->chunkLen = 0;
    }
    decode->chunkLen++;

    codeWordBitsRemaining = 0;
    curCodeWord = 0;

    while (decode->len != 0) {
        // Read a new code word.
        if (codeWordBitsRemaining == 0) {
            {
                u32 chunkByte1, chunkByte2, chunkByte3, chunkByte4;

                if (decode->chunkLen >= 1024) {
                    dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                    decode->src += 1024;
                    decode->chunkLen = 0;
                }
                chunkByte1 = D_800D81F0_D8DF0[decode->chunkLen++];

                if (decode->chunkLen >= 1024) {
                    dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                    decode->src += 1024;
                    decode->chunkLen = 0;
                }
                chunkByte2 = D_800D81F0_D8DF0[decode->chunkLen++];

                if (decode->chunkLen >= 1024) {
                    dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                    decode->src += 1024;
                    decode->chunkLen = 0;
                }
                chunkByte3 = D_800D81F0_D8DF0[decode->chunkLen++];

                if (decode->chunkLen >= 1024) {
                    dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                    decode->src += 1024;
                    decode->chunkLen = 0;
                }
                chunkByte4 = D_800D81F0_D8DF0[decode->chunkLen++];

                curCodeWord = (chunkByte1 << 24) + (chunkByte2 << 16) + (chunkByte3 << 8) + chunkByte4;
                codeWordBitsRemaining = 32;
            }
        }

        if (curCodeWord < 0) {
            {
                u32 nextByte;

                // Copy the next byte from the source to the destination.
                if (decode->chunkLen >= 1024) {
                    dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                    decode->src += 1024;
                    decode->chunkLen = 0;
                }
                nextByte = D_800D81F0_D8DF0[decode->chunkLen++];

                *(decode->dest++) = nextByte;
                decode->len--;
            }
        } else {
            {
                u32 back, back2, count;
                u16 back3;
                u8 *ptr;

                // Interpret the next two bytes as a distance to travel backwards and a
                // a length to read.
                if (decode->chunkLen >= 1024) {
                    dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                    decode->src += 1024;
                    decode->chunkLen = 0;
                }
                back = D_800D81F0_D8DF0[decode->chunkLen++];

                if (decode->chunkLen >= 1024) {
                    dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                    decode->src += 1024;
                    decode->chunkLen = 0;
                }
                back2 = D_800D81F0_D8DF0[decode->chunkLen++];

                back3 = (back << 8) + back2;
                count = (back << 8) >> 12;
                back3 &= 0xFFF;
                ptr = decode->dest - back3;
                if (count == 0) {
                    if (decode->chunkLen >= 1024) {
                        dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                        decode->src += 1024;
                        decode->chunkLen = 0;
                    }

                    count = 0x12;
                    count += D_800D81F0_D8DF0[decode->chunkLen++];
                } else {
                    count += 2;
                }
                decode->len -= count;

                while (count != 0) {
                    *(decode->dest++) = *(ptr - 1);
                    count--;
                    ptr++;
                }
            }
        }

        curCodeWord <<= 1;
        codeWordBitsRemaining--;
    }
}

void func_800187F4_193F4(DecodeStruct *decode) {
    s32 curCodeByte;
    s32 i;
    s32 byteValue;

    while (decode->len != 0) {
        if (decode->chunkLen >= 1024) {
            dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
            decode->src += 1024;
            decode->chunkLen = 0;
        }

        curCodeByte = D_800D81F0_D8DF0[decode->chunkLen++];
        if (curCodeByte < 0x80) {
            // No sign bit means we repeat the next byte n times.
            if (decode->chunkLen >= 1024) {
                dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                decode->src += 1024;
                decode->chunkLen = 0;
            }

            byteValue = D_800D81F0_D8DF0[decode->chunkLen++];

            for (i = 0; i < curCodeByte; i++) {
                *(decode->dest++) = byteValue;
            }
        } else {
            // Having the sign bit means we read the next n bytes from the input.
            curCodeByte = curCodeByte - 0x80;

            for (i = 0; i < curCodeByte; i++) {
                if (decode->chunkLen >= 1024) {
                    dmaRead(decode->src, D_800D81F0_D8DF0, sizeof(D_800D81F0_D8DF0));
                    decode->src += 1024;
                    decode->chunkLen = 0;
                }

                byteValue = D_800D81F0_D8DF0[decode->chunkLen++];
                *(decode->dest++) = byteValue;
            }
        }

        decode->len -= curCodeByte;
    }
}

void DecodeData(void *src, void *dest, s32 len, EDecodeType decodeType) {
    DecodeStruct decodeStruct;
    DecodeStruct *decodePtr = &decodeStruct;
    decodeStruct.src = (u32)src;
    decodeStruct.dest = (u8 *)dest;
    decodeStruct.len = len;
    decodeStruct.chunkLen = 1024;

    switch (decodeType) {
        case DECODE_NONE:
            func_80017BC0_187C0(decodePtr);
            break;

        case DECODE_LZ:
            func_80017C5C_1885C(decodePtr);
            break;

        case DECODE_SLIDE:
            func_80017ECC_18ACC(decodePtr);
            break;

        case DECODE_FSLIDE:
            func_80018378_18F78(decodePtr);
            break;

        case DECODE_RLE:
            func_800187F4_193F4(decodePtr);
            break;

        default:
            break;
    }
}
