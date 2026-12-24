#ifndef _GAME_OBJECT_H
#define _GAME_OBJECT_H

#include "ultra64.h"
#include "common_structs.h"
#include "process.h"

#define OM_GET_WORK_PTR(object, type) ((type *)(&((object)->work[0])))
#define OM_GET_DATA_PTR(object, type) ((type *)(((object)->data)))

// Bits of the state of objects and processes: omSetStatBit and omPrcSetStatBit.
#define OM_STAT_FREE 0x1 // unused entry
#define OM_STAT_USED 0x4
#define OM_STAT_NO_FUNC 0x8 // the function of the object is not called
#define OM_STAT_PAUSE 0x10 // stopped by the pause of a minigame or the debug menu
#define OM_STAT_NO_PAUSE 0x20 // keeps running during that pause
#define OM_STAT_ALL_PAUSE 0x40 // stopped by omAllPause
#define OM_STAT_NO_ALL_PAUSE 0x80 // keeps running during omAllPause

// Bits of omovlstat, the last argument of omOvlCallEx, omOvlGotoEx and omOvlHisChg.
#define OM_OVLSTAT_LARGE_BUF 0x1 // large buffers for the graphics
#define OM_OVLSTAT_BOARD 0x2 // small buffers, and the reverb of the board
#define OM_OVLSTAT_MINIGAME 0x4 // large buffers, the reverb of the minigame, and Start pauses
#define OM_OVLSTAT_PAUSE 0x10 // omSysObjInit creates the object for the pause
#define OM_OVLSTAT_PRACTICE_QUIT 0x20 // omSysObjInit creates the object that ends the practice
#define OM_OVLSTAT_FRAMEBUF_2 0x40 // two frame buffers
#define OM_OVLSTAT_FRAMEBUF_3 0x80 // three frame buffers
#define OM_OVLSTAT_REVERB_1 0x100 // 0x100 to 0x1000: this type of reverb
#define OM_OVLSTAT_REVERB_2 0x200
#define OM_OVLSTAT_REVERB_3 0x400
#define OM_OVLSTAT_REVERB_4 0x800
#define OM_OVLSTAT_REVERB_5 0x1000
#define OM_OVLSTAT_REVERB_KEEP 0x2000 // the reverb stays

#define OM_OBJ_TAG 31000 // tag of memory that is freed together with the objects

struct om_obj_data;
typedef void (*omObjFunc)(struct om_obj_data *);

typedef struct om_obj_data {
/* 0x00 */ u16 stat;
/* 0x02 */ s16 next_idx_alloc;
/* 0x04 */ s16 prio;
/* 0x06 */ s16 prev;
/* 0x08 */ s16 next;
/* 0x0A */ s16 next_idx;
/* 0x0C */ s16 group;
/* 0x0E */ u16 group_idx;
/* 0x10 */ u32 signals;
/* 0x14 */ omObjFunc func;
/* 0x18 */ Vec trans;
/* 0x24 */ Vec rot;
/* 0x30 */ Vec scale;
/* 0x3C */ u16 mdlcnt;
/* 0x40 */ s16* model;
/* 0x44 */ u16 mtncnt;
/* 0x48 */ s16* motion;
/* 0x4C */ u8 work[4];
/* 0x50 */ void* data;
} omObjData; //sizeof 0x54

/* a model placed on the board */
typedef struct Object_s {
/* 0x00 */ struct Object_s *prev;
/* 0x04 */ struct Object_s *next;
/* 0x08 */ u8 modelNo;
/* 0x09 */ s8 unk9;
/* 0x0A */ u16 flags;
/* 0x0C */ Vec coords;
/* 0x18 */ Vec rot;
/* 0x24 */ Vec scale;
/* 0x30 */ Vec velocity;
/* 0x3C */ omObjData* omObj1;
/* 0x40 */ omObjData* omObj2;
/* 0x44 */ s16 baseMotion;
/* 0x46 */ s16 motionNo;
} Object; //sizeof 0x48

extern f32 CZoomM[];
extern f32 CZoom;
extern Vec CRot;
extern Vec CenterM[];
extern Vec Center;
extern Vec CRotM[];

// src/objmain.c
void omInitObjMan(s16 numOfObjs, s32 numOfPrcs);
void omDestroyObjMan(void);
omObjData *omAddObj(s16 prio, u16 mdlcnt, u16 mtncnt, s16 group, omObjFunc func);
void omSetObjPrio(omObjData *obj, s16 prio);
void omDelObj(omObjData *obj);
void omSetStatBit(omObjData *obj, u16 stat);
void omPrcSetStatBit(Process *prc, s32 stat);
void omPrcResetStatBit(Process *prc, s32 stat);
void omSetTra(omObjData *obj, f32 x, f32 y, f32 z);
void omSetRot(omObjData *obj, f32 x, f32 y, f32 z);
void omSetSca(omObjData *obj, f32 x, f32 y, f32 z);
void omMakeGroup(u16 group, u16 max_objs);
omObjData **omGetGroupMemberList(s16 group);
omObjData *omGetGroupMember(s16 group, u16 idx);
void omSetObjFlagBit(omObjData *obj, s32 bits);
Process *omAddPrcObj(process_func func, u16 priority, s32 stackSize, s32 extDataSize);
Process *omAddChildPrcObj(process_func func, s32 priority, s32 stack_size, s32 extra_data_size, Process *parent);
s32 omDelPrcObj(Process *prc);
void omPrcSetDestructor(s32 unused, void *destructorFunc);
s32 omOvlCallEx(s32 overlayID, s16 event, u16 stat);
s32 omOvlReturnEx(s16 level);
void omOvlGotoEx(s32 overlayID, s16 event, u16 stat);
void omOvlHisChg(s16 level, s32 overlay, s16 event, s16 stat);
void omOvlKill(void);
void omMain(void);
u16 omPauseChk(void);
s32 omAllPause(void);
void omAllResume(void);
void omSysObjInit(void);

extern u16 omdispinfo;
extern s16 omDbgWinNo;
extern s32 fontcolor;
extern omObjFunc omObjFuncCur;
extern u16 omPadBtnDown[];
extern u16 omOvlChangeStage;
extern u8 omVideoModeReq; // number of frame buffers
extern u8 omPauseEnableF;
extern u8 pauseInfoDispF;
extern u8 omAllPauseF;

#endif //_GAME_OBJECT_H
