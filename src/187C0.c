/*
 * Decompression of the data archive: LZ, slide, fslide and run-length data.
 *
 * Mario Party 3: src/decode.c.
 */
#include "common.h"
#include "rom.h"

#define DECODE_CHUNK_SIZE 1024

/* reads the next part of the data from the ROM if the buffer is used up */
#define DECODE_FILL(decode)                                            \
    if ((decode)->chunkLen >= DECODE_CHUNK_SIZE) {                     \
        dmaRead((decode)->src, readBuffer, sizeof(readBuffer));        \
        (decode)->src += DECODE_CHUNK_SIZE;                            \
        (decode)->chunkLen = 0;                                        \
    }

extern u8 readBuffer[DECODE_CHUNK_SIZE]; // part of the data that was read last
extern u8 textBuffer[DECODE_CHUNK_SIZE]; // the last bytes that were written, for HuDecodeLZ

// Copies data that is not compressed.
void HuDecodeNone(DecodeStruct *decode) {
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

// Decompresses LZ data.
void HuDecodeLZ(DecodeStruct *decode) {
    u16 flag = 0;
    u16 windowPos = 958;
    s32 winTemp;
    s32 i;
    s32 byte1;
    s32 len;
    s32 copyVal;

    bzero(textBuffer, sizeof(textBuffer));

    while (decode->len) {
        flag = flag >> 1;
        if ((flag & 0x100) == 0) {
            DECODE_FILL(decode)
            byte1 = readBuffer[decode->chunkLen++];

            flag = 0xFF00 | (byte1 & 0xFF);
        }
        if ((flag & 0x1)) {
            u32 read_val;
            DECODE_FILL(decode)
            read_val = readBuffer[decode->chunkLen++];
            textBuffer[windowPos++] = *(decode->dest++) = read_val;
            windowPos &= 0x3FF;
            decode->len--;
        } else {
            DECODE_FILL(decode)
            byte1 = readBuffer[decode->chunkLen++];

            DECODE_FILL(decode)
            len = readBuffer[decode->chunkLen++];

            byte1 = byte1 | ((len & 0xC0) << 2);
            len = 3 + (len & 0x3F);

            for (i = 0; i < len; i++) {
                winTemp = windowPos++;
                *(decode->dest++) = (copyVal = textBuffer[(byte1 + i) & 0x3FF]);
                textBuffer[winTemp] = copyVal;
                windowPos &= 0x3FF;
            }
            decode->len -= i;
        }
    }
}

// Decompresses "slide" data.
void HuDecodeSlide(DecodeStruct *decode) {
    s32 codeWordBitsRemaining;
    s32 curCodeWord;
    u8 *destOrig;

    // Advance past the first 4 bytes.
    DECODE_FILL(decode)
    decode->chunkLen++;
    DECODE_FILL(decode)
    decode->chunkLen++;
    DECODE_FILL(decode)
    decode->chunkLen++;
    DECODE_FILL(decode)
    decode->chunkLen++;

    codeWordBitsRemaining = 0;
    curCodeWord = 0;
    destOrig = decode->dest;

    while (decode->len != 0) {
        // Read a new code word.
        if (codeWordBitsRemaining == 0) {
            u32 chunkByte1, chunkByte2, chunkByte3, chunkByte4;

            DECODE_FILL(decode)
            chunkByte1 = readBuffer[decode->chunkLen++];

            DECODE_FILL(decode)
            chunkByte2 = readBuffer[decode->chunkLen++];

            DECODE_FILL(decode)
            chunkByte3 = readBuffer[decode->chunkLen++];

            DECODE_FILL(decode)
            chunkByte4 = readBuffer[decode->chunkLen++];

            curCodeWord = (chunkByte1 << 24) + (chunkByte2 << 16) + (chunkByte3 << 8) + chunkByte4;
            codeWordBitsRemaining = 32;
        }

        if (curCodeWord < 0) {
            u32 nextByte;

            // Copy the next byte from the source to the destination.
            DECODE_FILL(decode)
            nextByte = readBuffer[decode->chunkLen++];

            *(decode->dest++) = nextByte;
            decode->len--;
        } else {
            u32 back, back2, count;
            u16 back3;
            u8 *ptr;

            // Interpret the next two bytes as a distance to travel backwards and
            // a length to read.
            DECODE_FILL(decode)
            back = readBuffer[decode->chunkLen++];

            DECODE_FILL(decode)
            back2 = readBuffer[decode->chunkLen++];

            back3 = (back << 8) + back2;
            count = (back << 8) >> 12;
            back3 &= 0xFFF;
            ptr = decode->dest - back3;
            if (count == 0) {
                DECODE_FILL(decode)

                count = 0x12;
                count += readBuffer[decode->chunkLen++];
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

        curCodeWord <<= 1;
        codeWordBitsRemaining--;
    }
}

// Decompresses "fslide" data, a faster variant of slide.
void HuDecodeFslide(DecodeStruct *decode) {
    s32 codeWordBitsRemaining;
    s32 curCodeWord;

    // Advance past the first 4 bytes.
    DECODE_FILL(decode)
    decode->chunkLen++;
    DECODE_FILL(decode)
    decode->chunkLen++;
    DECODE_FILL(decode)
    decode->chunkLen++;
    DECODE_FILL(decode)
    decode->chunkLen++;

    codeWordBitsRemaining = 0;
    curCodeWord = 0;

    while (decode->len != 0) {
        // Read a new code word.
        if (codeWordBitsRemaining == 0) {
            u32 chunkByte1, chunkByte2, chunkByte3, chunkByte4;

            DECODE_FILL(decode)
            chunkByte1 = readBuffer[decode->chunkLen++];

            DECODE_FILL(decode)
            chunkByte2 = readBuffer[decode->chunkLen++];

            DECODE_FILL(decode)
            chunkByte3 = readBuffer[decode->chunkLen++];

            DECODE_FILL(decode)
            chunkByte4 = readBuffer[decode->chunkLen++];

            curCodeWord = (chunkByte1 << 24) + (chunkByte2 << 16) + (chunkByte3 << 8) + chunkByte4;
            codeWordBitsRemaining = 32;
        }

        if (curCodeWord < 0) {
            u32 nextByte;

            // Copy the next byte from the source to the destination.
            DECODE_FILL(decode)
            nextByte = readBuffer[decode->chunkLen++];

            *(decode->dest++) = nextByte;
            decode->len--;
        } else {
            u32 back, back2, count;
            u16 back3;
            u8 *ptr;

            // Interpret the next two bytes as a distance to travel backwards and
            // a length to read.
            DECODE_FILL(decode)
            back = readBuffer[decode->chunkLen++];

            DECODE_FILL(decode)
            back2 = readBuffer[decode->chunkLen++];

            back3 = (back << 8) + back2;
            count = (back << 8) >> 12;
            back3 &= 0xFFF;
            ptr = decode->dest - back3;
            if (count == 0) {
                DECODE_FILL(decode)

                count = 0x12;
                count += readBuffer[decode->chunkLen++];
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

        curCodeWord <<= 1;
        codeWordBitsRemaining--;
    }
}

// Decompresses run-length data.
void HuDecodeRLE(DecodeStruct *decode) {
    s32 curCodeByte;
    s32 i;
    s32 byteValue;

    while (decode->len != 0) {
        DECODE_FILL(decode)

        curCodeByte = readBuffer[decode->chunkLen++];
        if (curCodeByte < 0x80) {
            // No sign bit means we repeat the next byte n times.
            DECODE_FILL(decode)

            byteValue = readBuffer[decode->chunkLen++];

            for (i = 0; i < curCodeByte; i++) {
                *(decode->dest++) = byteValue;
            }
        } else {
            // Having the sign bit means we read the next n bytes from the input.
            curCodeByte = curCodeByte - 0x80;

            for (i = 0; i < curCodeByte; i++) {
                DECODE_FILL(decode)

                byteValue = readBuffer[decode->chunkLen++];
                *(decode->dest++) = byteValue;
            }
        }

        decode->len -= curCodeByte;
    }
}

// Decompresses from ROM with the method given by decodeType.
void DecodeData(void *src, void *dest, s32 len, EDecodeType decodeType) {
    DecodeStruct decodeStruct;
    DecodeStruct *decodePtr = &decodeStruct;
    decodeStruct.src = src;
    decodeStruct.dest = (u8 *)dest;
    decodeStruct.len = len;
    decodeStruct.chunkLen = DECODE_CHUNK_SIZE;

    switch (decodeType) {
        case DECODE_NONE:
            HuDecodeNone(decodePtr);
            break;

        case DECODE_LZ:
            HuDecodeLZ(decodePtr);
            break;

        case DECODE_SLIDE:
            HuDecodeSlide(decodePtr);
            break;

        case DECODE_FSLIDE:
            HuDecodeFslide(decodePtr);
            break;

        case DECODE_RLE:
            HuDecodeRLE(decodePtr);
            break;

        default:
            break;
    }
}
