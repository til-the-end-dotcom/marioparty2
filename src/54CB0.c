/*
 * Board: the spaces ("masu") and the paths that connect them ("link"): loading, drawing, random picks
 * and the events that boards attach to them.
 *
 * Mario Party 3: src/overlays/ovl_80_shared_board/FA250.c.
 */
#include "common.h"
#include "game/board.h"
#include "enums.h"
#include "game/camera.h"
#include "game/matrix.h"
#include "libfuncs.h"
#include "game/save.h"
#include "game/sysflag.h"

extern u16 gTotalSpaces; // spaces of the current board
extern u8 mbMasuTypeBitTbl[];
extern s16 mbMasuBlockTblNum; // entries of mbMasuBlockTbl
extern s16 mbMasuBlockTblExtNum; // entries of mbMasuBlockTblExt
extern s16 mbMasuBlockTblExt[]; // spaces that never get a hidden block
extern s16 mbMasuBlockTbl[]; // spaces that the first five hidden blocks avoid
extern s32 mbMasuArrowAngleNum;
extern f32 mbMasuArrowAngleTbl[];
extern s16 mbMasuStarTbl[];
extern void* mbMasuFileData;
extern void* mbMasuEventList2;
extern void* mbMasuEventList3;
extern void* mbMasuEventList4;
extern void* mbMasuEventList5;
extern u16 mbMasuLinkNum;
extern SpaceData* mbMasuData;
extern LinkData* mbMasuLinkData;
extern u16 mbMasuDispF;
extern s32 mbMasuEventResultCur;
extern u8* mbMasuBmpTbl[18]; // space form images
extern s16 mbMasuBmpMode;
extern s32 mbMasuBmpFileTbl2[18];
extern s32 mbMasuBmpFileTbl3[18];
extern s32 mbMasuBmpFileTbl[18];
extern s32 mbMasuBmpFileTbl4[18];
extern s32 mbMasuBmpMapFileTbl[18];

extern Gfx mbMasuDrawDL[];
extern Vtx mbMasuVtx32[]; // corners of a space for a picture of 32 by 32
extern Vtx mbMasuVtx8[]; // the same for 8 by 8
extern f32 mbMasuScaleTbl[];
extern f32 mbMasuScaleTbl2[];

void MBMasuBmpKill(void);
void MBMasuBmpCreate(s16 modeNo);
void MBMasuDraw(Gfx **dl, Mtx *mtxList, u8 camIndex);
void sMBMasuShrinkProc(void);
void sMBMasuGrowProc(void);

// Load the picture of each space type from one of the sets: 0 board, 1 small, 2 minigame coaster,
// 3 board while starModeF is set, 4 small for the map.
void MBMasuBmpCreate(s16 modeNo) {
    s32 *files;
    s32 i;

    mbMasuBmpMode = modeNo;
    switch (modeNo) {
        case 0:
            files = mbMasuBmpFileTbl2;
            break;
        case 1:
            files = mbMasuBmpFileTbl3;
            break;
        default:
            files = mbMasuBmpFileTbl;
            break;
        case 3:
            files = mbMasuBmpFileTbl4;
            break;
        case 4:
            files = mbMasuBmpMapFileTbl;
            break;
    }
    for (i = 0; i < ARRAY_COUNT(mbMasuBmpTbl); i++) {
        if (files[i] != 0) {
            mbMasuBmpTbl[i] = DataRead(files[i]);
        } else {
            mbMasuBmpTbl[i] = NULL;
        }
    }
}

// Free the space type pictures.
void MBMasuBmpKill(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbMasuBmpTbl); i++) {
        if (mbMasuBmpTbl[i] != NULL) {
            DataClose(mbMasuBmpTbl[i]);
        }
        mbMasuBmpTbl[i] = NULL;
    }
}

// Set up the board spaces: load the pictures and forget the spaces and arrows of the last board.
void MBMasuInit(void) {
    if (mbBoardData.starModeF != 0) {
        MBMasuBmpCreate(3);
    } else {
        MBMasuBmpCreate(0);
    }
    mbMasuFileData = NULL;
    mbMasuArrowAngleNum = 0;
}

// Add one direction to the list of arrow angles, up to eight.
void MBMasuArrowAngleAdd(f32 angle) {
    if (mbMasuArrowAngleNum != 8) {
        mbMasuArrowAngleTbl[mbMasuArrowAngleNum++] = angle;
    }
}

// Frees the space type pictures when the board closes.
void MBMasuClose(void) {
    MBMasuBmpKill();
}

// Switch to another set of space pictures.
void MBMasuBmpChange(s16 modeNo) {
    MBMasuBmpKill();
    MBMasuBmpCreate(modeNo);
}

// Record the space where star number starNo can appear.
void MBMasuStarSet(s32 starNo, s16 spaceIdx) {
    mbMasuStarTbl[starNo] = spaceIdx;
}

// Draw the space pictures on the ground.
void MBMasuDraw(Gfx **dl, Mtx *mtxList, u8 camIndex) {
    GW_SYSTEM *system = &GwSystem;
    f32 mtx[4][4];
    Vec2f vec;
    Vtx *vtx;
    f32 *scales;
    f32 scale;
    SpaceData *space;
    Mtx *out;
    s32 markerNo = 0;
    s32 type;
    s32 j;
    u16 count;
    s16 size;

    if (camIndex == 0 && mbMasuDispF != 0) {
        gSPDisplayList((*dl)++, mbMasuDrawDL);
        Hu3DCamDisplayListSet(0, dl);
        Hu3DCamScissorApply(0, dl);
        MBCameraPos3DGet(&vec);
        switch (mbMasuBmpMode) {
            case 0:
            case 3:
                size = 32;
                vtx = (Vtx *)OS_K0_TO_PHYSICAL(mbMasuVtx32);
                scales = mbMasuScaleTbl;
                break;
            case 1:
            case 4:
                size = 8;
                vtx = (Vtx *)OS_K0_TO_PHYSICAL(mbMasuVtx8);
                scales = mbMasuScaleTbl;
                break;
            default:
                size = 32;
                vtx = (Vtx *)OS_K0_TO_PHYSICAL(mbMasuVtx32);
                scales = mbMasuScaleTbl2;
                break;
        }
        for (type = 0; type < 18; type++) {
            if (mbMasuBmpTbl[type] == NULL) {
                continue;
            }
            scale = scales[type];
            gDPLoadTextureBlock((*dl)++, mbMasuBmpTbl[type] + 0x10, G_IM_FMT_RGBA, G_IM_SIZ_32b, size, size, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK,
                                G_TX_NOLOD, G_TX_NOLOD);
            space = NULL;
            if (type == 16) {
                if (_CheckFlag(FLAG_STADIUM) || _CheckFlag(FLAG_COASTER)) {
                    continue;
                }
                if (system->current_board_index != 8) {
                    space = GetSpaceData(mbMasuStarTbl[system->star_spawn_indices[system->current_star_spawn]]);
                }
            } else if (type == 17) {
                if (_CheckFlag(FLAG_STADIUM) || _CheckFlag(FLAG_COASTER)) {
                    continue;
                }
                if (system->current_star_space != -1 && system->current_board_index != 8) {
                    space = GetSpaceData(mbMasuStarTbl[system->current_star_space]);
                }
            }
            for (j = 0; j < (count = gTotalSpaces); j++) {
                if (j == 0 && space != NULL) {
                    j = count;
                } else {
                    space = GetSpaceData(j);
                    if (space->space_type != type) {
                        continue;
                    }
                    if (!(space->flags & 1)) {
                        continue;
                    }
                }
                HuMtxL2F(mtx, mtxList + 1);
                Hu3DMtxTransApply(mtx, space->coords.x, space->coords.y, space->coords.z);
                if (type == SPACE_ARROW && markerNo < mbMasuArrowAngleNum) {
                    Hu3DMtxRotYApply(mtx, mbMasuArrowAngleTbl[markerNo++]);
                }
                Hu3DMtxScaleApply(mtx, scale * space->rot.x, 1.0f, scale * space->rot.z);
                out = &MTXBuf[MTXBufNum++];
                HuMtxF2L(mtx, out);
                gSPMatrix((*dl)++, OS_K0_TO_PHYSICAL(out), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPVertex((*dl)++, vtx, 4, 0);
                gSP1Quadrangle((*dl)++, 0, 1, 2, 3, 0);
            }
        }
    }
}

// Follows an offset in the space data: the 16 bits at base + offset tell where the data begins, counted from base.
u16 *MBMasuDataPtrGet(u16 *base, s32 offset) {
    return (u16 *)((u8 *)base + *(u16 *)((u8 *)base + offset));
}

// Read a board's space and chain data.
s32 MBMasuCreate(s32 dirId, s32 fileId) {
    f32 coords[3];
    LinkData* link;
    SpaceData* space;
    s16* spaceList;
    u16* data;
    s32 i;
    s32 j;
    u16* linkData;

    mbMasuFileData = DataRead((dirId << 16) | (s16)fileId);
    if (mbMasuFileData != NULL) {
        mbMasuEventList2 = NULL;
        mbMasuEventList3 = NULL;
        mbMasuEventList4 = NULL;
        mbMasuEventList5 = NULL;
        data = mbMasuFileData;
        gTotalSpaces = data[0];
        mbMasuLinkNum = data[1];
        mbMasuData = HuMemMemoryAllocTemp(gTotalSpaces * sizeof(SpaceData));
        data = MBMasuDataPtrGet(mbMasuFileData, 4);
        space = mbMasuData;
        for (i = 0; i < gTotalSpaces; i++) {
            space->flags = 1;
            space->attr = *data++;
            space->space_type = *data++;
            coords[0] = space->coords.x = (((f32*)data))[0] * 5.0f * MBBackMdlScaleGet();
            coords[1] = space->coords.y = (((f32*)data))[1] * 5.0f * MBBackMdlScaleGet();
            coords[2] = space->coords.z = (((f32*)data))[2] * 5.0f * MBBackMdlScaleGet();
            data += 6;
            space->rot.x = MBBackMdlScaleGet();
            space->rot.y = MBBackMdlScaleGet();
            space->rot.z = MBBackMdlScaleGet();
            space->event_list = NULL;
            space += 1;
        }
        mbMasuLinkData = HuMemMemoryAllocTemp(mbMasuLinkNum * sizeof(LinkData));
        linkData = MBMasuDataPtrGet(mbMasuFileData, 6);
        link = mbMasuLinkData;
        for (i = 0; i < mbMasuLinkNum; i++) {
            data = MBMasuDataPtrGet(linkData, i * 2);
            link->chainIndicies = *data++;
            link->spaces = HuMemMemoryAllocTemp(link->chainIndicies * sizeof(s16));
            spaceList = link->spaces;
            for (j = 0; j < link->chainIndicies; j++) {
                *spaceList++ = *data++;
            }
            link += 1;
        }
        DataClose(mbMasuFileData);
        Hu3DLayerHookSet(1, MBMasuDraw);
        mbMasuDispF = 1;
    }
    mbMasuBlockTblNum = 0;
    mbMasuBlockTblExtNum = 0;

    return 0;
}

// Free the board's space and path data and remove the space draw hook.
void MBMasuKill(void) {
    LinkData *link;
    s32 i;

    if (mbMasuFileData != NULL) {
        mbMasuFileData = NULL;
        mbMasuDispF = 0;
        HuMemMemoryFreeTemp(mbMasuData);
        link = mbMasuLinkData;
        for (i = 0; i < mbMasuLinkNum; i++, link++) {
            HuMemMemoryFreeTemp(link->spaces);
        }
        HuMemMemoryFreeTemp(mbMasuLinkData);
        Hu3DLayerHookSet(1, NULL);
    }
}

// Data of a space. Mario Party 3: MBMasuGet
SpaceData *GetSpaceData(s16 spaceIdx) {
    return &mbMasuData[spaceIdx];
}

// Space number at position spaceIdx of path linkIdx.
s16 MBMasuLinkMasuIdGet(u16 linkIdx, u16 spaceIdx) {
    return mbMasuLinkData[linkIdx].spaces[spaceIdx];
}

// Number of spaces in path linkIdx.
s16 MBMasuLinkNumGet(u16 linkIdx) {
    return mbMasuLinkData[linkIdx].chainIndicies;
}

// Position of a space within a path, or -1 if it is not on it.
s16 sMBMasuLinkIdxFind(s16 spaceIdx, s16 linkIdx) {
    s32 i;

    for (i = 0; i < MBMasuLinkNumGet(linkIdx); i++) {
        if (MBMasuLinkMasuIdGet(linkIdx, i) == spaceIdx) {
            return i;
        }
    }
    return -1;
}

// Find the chain and index holding a space.
void MBMasuLinkFind(s16 spaceIdx, s16 *link, s16 *index) {
    s32 i;
    s32 j;

    for (i = 0; i < mbMasuLinkNum; i++) {
        for (j = 0; j < MBMasuLinkNumGet(i); j++) {
            if (MBMasuLinkMasuIdGet(i, j) == spaceIdx) {
                *link = i;
                *index = j;
                return;
            }
        }
    }
}

// Finds the chain and index holding a space, skipping the chain given in *linkNo.
s16 MBMasuLinkFindOther(s16 spaceIdx, s16 *linkNo, s16 *idxOut) {
    s16 link;
    s32 i;

    for (i = 0; i < mbMasuLinkNum; i++) {
        if (*linkNo == i) {
            continue;
        }
        link = sMBMasuLinkIdxFind(spaceIdx, i);
        if (link != -1) {
            *linkNo = i;
            *idxOut = link;
            return 0;
        }
    }
    return -1;
}

// Put all four players on the first space without a type, or at the start of path 0 if there is none.
void MBPlayerStartMasuSet(void) {
    LinkData *chain;
    s16 *space;
    s16 i;
    s16 j;
    s16 k;

    chain = mbMasuLinkData;

    for (i = 0; i < mbMasuLinkNum; i++) {
        space = chain->spaces;

        for (j = 0; j < chain->chainIndicies; j++) {
            if (GetSpaceData(*space)->space_type == SPACE_NONE) {
                for (k = 0; k < 4; k++) {
                    MBMoveMasuSet(k, i, j);
                }
                return;
            }
            space++;
        }
        chain++;
    }

    for (k = 0; k < 4; k++) {
        MBMoveMasuSet(k, 0, 0);
    }
}

// Pick a space of the wanted types in a chain, at random.
s16 MBMasuLinkRandomGet(u16 typeMask, u16 linkIdx) {
    s32 linkNum;
    s32 i;
    u8 count;

    linkNum = MBMasuLinkNumGet(linkIdx);
    count = (rand8() % 30) + 1;
    
    for (i = 0;;) {
        if (mbMasuTypeBitTbl[GetSpaceData(MBMasuLinkMasuIdGet(linkIdx, i))->space_type & 0xF] & typeMask) {
            if (--count == 0) {
                break;
            }
        }
        
        i++;
        if (i >= linkNum) {
            i = 0;
        }
    }
    return i;
}

// Pick a random space for a hidden block, avoiding the excluded lists. blockNo counts the blocks placed so far.
s16 MBMasuBlockGet(u16 typeMask, u8 blockNo) {
    u8 masuNo;
    SpaceData* space;
    s32 i, j;
    masuNo = 0;

    for (i = 0; i < gTotalSpaces; i++) {
        space = GetSpaceData(i);
        if (mbMasuTypeBitTbl[space->space_type & 0xF] & typeMask) {
            masuNo++;
        }
    }

    masuNo -= mbMasuBlockTblExtNum;
    if (blockNo < 5) {
        masuNo -= mbMasuBlockTblNum;
    }

    masuNo = MBRand(masuNo);

    for (i = 0;; i = (++i < gTotalSpaces) ? i : 0) {
        space = GetSpaceData(i);
        for (j = 0; j < mbMasuBlockTblExtNum; j++) {
            if (mbMasuBlockTblExt[j] == i) {
                break;
            }
        }

        if (j == mbMasuBlockTblExtNum) {
            if (blockNo < 5) {
                for (j = 0; j < mbMasuBlockTblNum; j++) {
                    if (mbMasuBlockTbl[j] == i) {
                        break;
                    }
                }

                if (j == mbMasuBlockTblNum) {
                    if (mbMasuTypeBitTbl[space->space_type & 0xF] & typeMask) {
                        if (masuNo == 0) {
                            break;
                        }
                        masuNo--;
                    }
                }
            } else {
                if (mbMasuTypeBitTbl[space->space_type & 0xF] & typeMask) {
                    if (masuNo == 0) {
                        break;
                    }
                    masuNo--;
                }
            }
        }
    }
    return i;
}

// Change a space's type.
void MBMasuTypeSet(s16 spaceIdx, s32 newSpaceType) {
    GetSpaceData(spaceIdx)->space_type = newSpaceType;
}

// Unused in the game: change every space of one type in a path to another type.
void MBMasuLinkTypeReplace(u16 linkNo, u16 curSpaceType, u8 newSpaceType) {
    s32 linkSpaceCount;
    SpaceData *space;
    s32 i;

    linkSpaceCount = MBMasuLinkNumGet(linkNo);

    for (i = 0; i < linkSpaceCount; i++) {
        space = GetSpaceData(MBMasuLinkMasuIdGet(linkNo, i));
        if (space->space_type == curSpaceType) {
            space->space_type = newSpaceType;
        }
    }
}

// Enlarge a space by 0.03, shrink it back over a few frames, then end.
void sMBMasuPopProc(void) {
    SpaceData* space;
    f32 base;
    f32 scale;
    Process* proc =  HuPrcCurrentGet();

    space = GetSpaceData((s16)(s32)proc->user_data);
    base = space->rot.x;
    scale = base + 0.03f;
    if (mbMasuFileData != NULL) {
        while (1) {
            HuPrcVSleep();
            
            scale -= 0.005f;
            if (scale <= base) {
                scale = base;
            }
            
            space->rot.x = scale;
            space->rot.z = scale;
            if ((scale <= base) || (mbMasuFileData == NULL)) {
                break;
            }            
        }
    }
    omDelPrcObj(NULL);
}

// Make a space swell briefly.
void MBMasuPopStart(s16 spaceIdx) {
    omAddPrcObj(sMBMasuPopProc, 0xEF00, 0, 0)->user_data = (void *)(s32)spaceIdx;
}

// Shrinks a space until it can't be seen, then ends.
void sMBMasuShrinkProc(void) {
    Process *process = HuPrcCurrentGet();
    SpaceData *space = GetSpaceData((s16)(s32)process->user_data);
    f32 scale = 1.0f;

    if (mbMasuFileData != NULL) {
        while (1) {
            HuPrcVSleep();
            scale -= 0.1f;
            if (scale <= 0.0f) {
                scale = 0.0f;
            }
            space->rot.x = scale;
            space->rot.z = scale;
            if (scale <= 0.0f || mbMasuFileData == NULL) {
                break;
            }
        }
    }
    omDelPrcObj(NULL);
}

// Makes a space shrink away.
void MBMasuShrinkStart(s16 spaceIdx) {
    omAddPrcObj(sMBMasuShrinkProc, 0xEF00, 0, 0)->user_data = (void *)(s32)spaceIdx;
}

// Lets a space grow to its normal size, then ends.
void sMBMasuGrowProc(void) {
    Process *process = HuPrcCurrentGet();
    SpaceData *space = GetSpaceData((s16)(s32)process->user_data);
    f32 scale = 0.0f;

    if (mbMasuFileData != NULL) {
        while (1) {
            HuPrcVSleep();
            scale += 0.1f;
            if (scale >= 1.0f) {
                scale = 1.0f;
            }
            space->rot.x = scale;
            space->rot.z = scale;
            if (scale >= 1.0f || mbMasuFileData == NULL) {
                break;
            }
        }
    }
    omDelPrcObj(NULL);
}

// Makes a space grow to its normal size.
void MBMasuGrowStart(s16 spaceIdx) {
    omAddPrcObj(sMBMasuGrowProc, 0xEF00, 0, 0)->user_data = (void *)(s32)spaceIdx;
}

// Attach an event list to a space; numbers -2 to -5 set four board-wide lists instead.
void MBMasuEventSet(s16 spaceIdx, void *list) {
    switch (spaceIdx) {
        case -2:
            mbMasuEventList2 = list;
            break;
        case -3:
            mbMasuEventList3 = list;
            break;
        case -4:
            mbMasuEventList4 = list;
            break;
        case -5:
            mbMasuEventList5 = list;
            break;
        default:
            GetSpaceData(spaceIdx)->event_list = list;
            break;
    }
}

// Attach every entry of a board's event table, up to the entry with space -1.
void MBMasuEventTblAdd(event_table_entry *tbl) {
    event_table_entry *entry;

    for (entry = tbl; entry->space_index != -1; entry++) {
        MBMasuEventSet(entry->space_index, entry->event_list);
    }
}

// Run the events of the given kind attached to a space.
s32 MBMasuEventCall(s16 spaceIdx, s16 type) {
    event_list_entry *entry;
    Process *proc;
    s16 prevSpace;
    s32 ret;

    if ((GwSystem.current_player_index == 4) && (type != 1)) {
        return 0;
    }

    switch (spaceIdx) {
        case -2: entry = mbMasuEventList2; break;
        case -3: entry = mbMasuEventList3; break;
        case -4: entry = mbMasuEventList4; break;
        case -5: entry = mbMasuEventList5; break;
        default: entry = GetSpaceData(spaceIdx)->event_list;     break;
    }

    ret = 0;
    prevSpace = MBMasuCurGet();
    MBMasuCurSet(spaceIdx);

    if (entry != NULL) {
        while (entry->activation_type != 0) {
            if (entry->activation_type == type) {
                mbMasuEventResultCur = 0;
                switch (entry->execution_type) {
                    case 1:
                        entry->event_fn();
                        break;
                    case 2:
                        proc = HuPrcCurrentGet();
                        HuPrcChildLink(proc, omAddPrcObj(entry->event_fn, 0x4800, 0, 0));
                        HuPrcChildWatch();
                        break;
                }
                ret |= mbMasuEventResultCur;
            }
            entry++;
        }
    }

    MBMasuCurSet(prevSpace);
    return ret;
}

// Set the value that the running event hands back.
void MBMasuEventResultSet(s32 result) {
    mbMasuEventResultCur = result;
}

// Set the current space.
void MBMasuCurSet(s16 spaceIdx) {
    GwSystem.curPlayerAbsSpaceIndex = spaceIdx;
}

// The current space.
s16 MBMasuCurGet(void) {
    return GwSystem.curPlayerAbsSpaceIndex;
}

// Pick a random blue space for a hidden block.
s16 MBMasuKakusiBlockGet(u8 blockNo) {
    return MBMasuBlockGet(1 << SPACE_BLUE, blockNo);
}

// Set the spaces that the first five hidden blocks avoid. The list ends with -1.
void MBMasuBlockTblSet(s16 *tbl) {
    s32 i;

    for (i = 0; *tbl != -1; i++) {
        mbMasuBlockTbl[i] = *tbl++;
    }
    
    mbMasuBlockTblNum = i;
}

// Set the spaces that never get a hidden block. The list ends with -1.
void MBMasuBlockTblExtSet(s16 *tbl) {
    s32 i;

    for (i = 0; *tbl != -1; i++) {
        mbMasuBlockTblExt[i] = *tbl++;
    }
    
    mbMasuBlockTblExtNum = i;
}
