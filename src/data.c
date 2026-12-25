/*
 * The data archive of the cartridge: reads and decompresses files by directory and number, into the
 * main or the temporary heap.
 *
 * Mario Party 3: src/data.c.
 */
#include "common.h"
#include "game/data.h"
#include "game/malloc.h"
#include "rom.h"

#define FILE_BLOCK_SIZE 0x400 // the FileRead functions read this much at once

// Only the first field is used.
typedef struct
{
    u8* tablePtr;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
} HuDataInfo;

// Read the directory table at the start of the file system.
void DataInit(u8* fsRomPtr)
{
    s32 dirTblSize;
    HuArchive * archiveHeader;

    DataRomAddr = fsRomPtr;
    archiveHeader = &gArchive;

    dmaRead(fsRomPtr, archiveHeader, 16);

    DataDirMax = archiveHeader->count;
    dirTblSize = archiveHeader->count * 4;
    DataDirTbl = (s32 *)HuMemMemoryAllocPerm(dirTblSize);

    dmaRead((u8*)fsRomPtr + 4, DataDirTbl, dirTblSize);

    DataFileRomAddr = DataRomAddr;
    DataFileMax = DataDirMax;
    DataFileTbl = DataDirTbl;
}

// Read a file's header: ROM address of the data, decoded size and compression type.
void DataInfoRead(EArchiveType type, s32 index, HuFileInfo* info)
{
    HuArchive* archiveHeader;
    archiveHeader = &gArchive;

    switch (type) {
        case ARCHIVE_DIRECT:
            info->bytes = (u8 *)DataRomAddr + DataDirTbl[index];
            break;
        case ARCHIVE_CACHED:
            info->bytes = (u8 *)DataFileRomAddr + DataFileTbl[index];
            break;
    }

    dmaRead(info->bytes, archiveHeader, 16);

    info->bytes += 8;
    info->size = archiveHeader->count;
    info->compType = archiveHeader->offsets[0];
}

/**
 * Reads a file from the main filesystem and decodes it.
 * File is in the permanent heap.
 */
void* DataRead(s32 dirAndFile)
{
    u32 dir;
    u32 file;

    dir = dirAndFile >> 16;
    file = dirAndFile & 0xFFFF;

    if (dir < DataDirMax) {
        DataDirInit(ARCHIVE_DIRECT, dir);

        if (file < DataFileMax) {
            return DataDecode(ARCHIVE_CACHED, file);
        }
    }

    return NULL;
}

// As DataRead, but in the temporary heap.
void* DataReadTemp(s32 dirAndFile)
{
    u32 dir;
    u32 file;

    dir = dirAndFile >> 16;
    file = dirAndFile & 0xFFFF;

    if (dir < DataDirMax) {
        DataDirInit(ARCHIVE_DIRECT, dir);

        if (file < DataFileMax) {
            return DataDecodeTemp(ARCHIVE_CACHED, file);
        }
    }

    return NULL;
}

/**
 * Read file, allocate space in perm heap, decode it.
 */
void * DataDecode(EArchiveType type, s32 index) {
    HuFileInfo info;
    void * ret;

    DataInfoRead(type, index, &info);
    ret = HuMemMemoryAllocPerm((info.size + 1) & ~1);
    if (ret != NULL) {
        DecodeData(info.bytes, ret, info.size, info.compType);
    }
    return ret;
}

/**
 * Read file, allocate space in temp heap, decode it.
 */
void * DataDecodeTemp(EArchiveType type, s32 index) {
    HuFileInfo info;
    void * ret;

    DataInfoRead(type, index, &info);
    ret = HuMemMemoryAllocTemp((info.size + 1) & ~1);
    if (ret != NULL) {
        DecodeData(info.bytes, ret, info.size, info.compType);
    }
    return ret;
}

// Free a file read with DataRead.
void DataClose(void * data)
{
    if (data != NULL) {
        HuMemMemoryFreePerm(data);
    }
}

// Free a file read with DataReadTemp.
void DataCloseTemp(void * data)
{
    if (data != NULL) {
        /* ! - should be HuMemMemoryFreeTemp, but is fine
            because Free is independent of the heap and does not need
            a source heap */
        HuMemMemoryFreePerm(data);
    }
}

// Cache the file table of a directory, unless it is cached already.
void DataDirInit(EArchiveType type, s32 dir)
{
    s32 dirCount;
    HuArchive * fsHeader;
    HuDataInfo info;

    info.tablePtr = &DataRomAddr[DataDirTbl[dir]];

    if (DataFileRomAddr != info.tablePtr) {
        if (DataFileRomAddr != DataRomAddr) {
            HuMemMemoryFreePerm(DataFileTbl);
        }

        DataFileRomAddr = info.tablePtr;

        fsHeader = &gArchive;
        dmaRead(DataFileRomAddr, fsHeader, 16);

        DataFileMax = gArchive.count;
        dirCount = DataFileMax * 4;
        DataFileTbl = HuMemMemoryAllocPerm(dirCount);

        dmaRead((info.tablePtr + 4), DataFileTbl, dirCount);
    }
}

// Unused in the game: the functions from here on read an uncompressed file in small parts.

// Opens a file for reading byte by byte.
HuFileInfoD * FileCreate(EArchiveType type, s32 index)
{
    HuFileInfo info;
    HuFileInfoD * dataInfo; // ! - deprecated

    dataInfo = HuMemMemoryAllocPerm(sizeof(HuFileInfoD));
    if (dataInfo == NULL) return NULL;

    DataInfoRead(type, index, &info);

    dataInfo->size      = info.size;
    dataInfo->compType  = info.compType;
    dataInfo->block     = HuMemMemoryAllocPerm(FILE_BLOCK_SIZE);
    dataInfo->readF      = 1;
    dataInfo->blockPos      = 0;
    dataInfo->bytes     =
    dataInfo->bytesCopy = info.bytes;

    return dataInfo;
}

// Closes a file opened with FileCreate.
void FileClose(HuFileInfoD * info)
{
    HuMemMemoryFreePerm(info->block);
    HuMemMemoryFreePerm(info);
}

// The next byte of an open file, or -1 at its end.
s32 FileRead(HuFileInfoD * info)
{
    if (((info->bytesCopy - info->bytes) + info->blockPos) >= info->size) {
        return -1;
    }

    if (info->blockPos >= FILE_BLOCK_SIZE) {
        info->readF = 1;
        info->bytesCopy = (void* ) (info->blockPos + info->bytesCopy);
        info->blockPos = 0;
    }

    if (info->readF != 0) {
        info->readF = 0;
        dmaRead(info->bytesCopy, info->block, FILE_BLOCK_SIZE);
    }

    return info->block[info->blockPos++];
}

// Reads count items of size bytes from an open file.
s32 FileReadBuf(s8 * dst, s32 size, s32 count, HuFileInfoD * info)
{
    s32 byte;
    s8* p;

    s32 i = 0;
    s32 b = size * count;
    p = dst;

    while (TRUE)
    {
        byte = FileRead(info);

        if (byte == -1) {
            break;
        }

        *p = byte;
        ++i;

        if (i >= b) {
            break;
        }

        p++;
    }
    return i;
}

// Moves the read position. whence: 0 from the start, 1 from here, 2 from the end.
void FileSeek(HuFileInfoD * info, s32 offset, s32 whence)
{
    switch (whence) {
        case 0:
            whence = (u32)(info->bytes + offset);
            break;
        case 1:
            whence = (u32)(info->bytesCopy + info->blockPos + offset);
            break;
        case 2:
            whence = (u32)(info->bytes + info->size + offset);
            break;
        default:
            return;
    }
    whence = ((u32)whence < (u32)info->bytes) ? (u32)info->bytes : (u32)whence;
    whence = ((u32)whence >= (u32)(info->bytes + info->size)) ? (u32)(info->bytes + info->size - 1) : (u32)whence;

    if (((u32)whence < (u32)info->bytesCopy) || ((u32)whence >= (u32)(info->bytesCopy + FILE_BLOCK_SIZE))) {
        info->readF = 1;
        info->blockPos = whence & 1;
        info->bytesCopy = (u8*)(whence - info->blockPos);
    } else {
        info->blockPos = whence - (u32)info->bytesCopy;
    }
}
