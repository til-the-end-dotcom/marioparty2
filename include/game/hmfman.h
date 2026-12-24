#ifndef _GAME_HMFMAN_H
#define _GAME_HMFMAN_H

#include "ultra64.h"
#include "common_structs.h"

#define HU3D_MODEL_MAX 128

// Attributes of a model. ModelRead and Hu3DModelCreate take the same bits.
#define HU3D_ATTR_STATIC 0x1 // the display lists are built once; without it they are made again for every frame
#define HU3D_ATTR_TEX_RELOAD 0x2 // load textures and palettes again that have the name of a loaded one
#define HU3D_ATTR_DISPOFF 0x4 // not drawn
#define HU3D_ATTR_FREE_FILE 0x8 // free the file after loading it
#define HU3D_ATTR_FREE_SRC 0x10 // free the loaded vertices and faces, so that the model can't be built again
#define HU3D_ATTR_AA_MASK 0x60 // antialiasing: AA_FULL, AA_EDGE or none
#define HU3D_ATTR_AA_FULL 0x20
#define HU3D_ATTR_AA_EDGE 0x40
#define HU3D_ATTR_ZBUF_MASK 0x180 // 0 and 0x100 leave the depth buffer out
#define HU3D_ATTR_LIGHT 0x200 // the lights take the color of the material
#define HU3D_ATTR_UCODE_MASK 0x1C00U // microcode that draws the model, HU3D_ATTR_UCODE
#define HU3D_ATTR_CULL_BOX 0x2000 // leave objects out whose bounding box is off the screen (needs STATIC)
#define HU3D_ATTR_HOOK 0x4000 // placed on an object of another model, Hu3DModelHookSet
#define HU3D_ATTR_NOPAUSE 0x8000 // the motion goes on while the game is paused
#define HU3D_ATTR_COLOR 0x10000 // colored with Hu3DModelColorSet
#define HU3D_ATTR_TEX_OPAQUE 0x20000 // textures have no holes
#define HU3D_ATTR_NOCAMERA 0x40000 // the position does not go through the camera
#define HU3D_ATTR_BLANK 0x80000 // color and alpha are always 0
#define HU3D_ATTR_LOAD_POINTS 0x200000 // also load the points and the camera of the file
#define HU3D_ATTR_VTXANM 0x400000 // prepare the model for a vertex animation

#define HU3D_ATTR_UCODE(attr) (((attr) >> 10) & 7)

// Attributes of an object of a model (HmfObjData.attr).
#define HMF_OBJATTR_FILTER_MASK 0x180 // texture filter, an index into Hu3DFilterModeTbl
#define HMF_OBJATTR_DITHER_MASK 0x600
#define HMF_OBJATTR_CULL_BACK 0x2000
#define HMF_OBJATTR_CUTOUT 0x8000 // dithered alpha, written to the depth buffer
#define HMF_OBJATTR_XLU 0x10000 // translucent: drawn after the others, far ones first
#define HMF_OBJATTR_SPLIT 0x20000 // the faces share no vertices, so that Hu3DModelExplodeSet can move them
#define HMF_OBJATTR_TEXANM 0x40000 // one of the textures is animated
#define HMF_OBJATTR_KEEP_MODE 0x80000 // keep the render mode of the object before
#define HMF_OBJATTR_VTXCOLOR 0x200000 // only the shade color and alpha, translucent
#define HMF_OBJATTR_SORT_NEAR 0x01000000 // near objects first
#define HMF_OBJATTR_HILITE 0x06000000 // drawn a second time with a highlight; the value picks the texture
#define HMF_OBJATTR_REFLECT 0x08000000 // reflection mapping
#define HMF_OBJATTR_BILLBOARD 0x70000000 // turned to the camera
#define HMF_OBJATTR_DECAL 0x80000000 // lies on another surface

// Attributes of a motion, Hu3DMotionAttrChange.
#define HU3D_MOTATTR_PAUSE 1
#define HU3D_MOTATTR_LOOP 2
#define HU3D_MOTATTR_REV 4 // backwards
#define HU3D_MOTATTR_STOP 8 // the same as PAUSE

#define HU3D_MOTION_MAX 128
#define HU3D_UCODE_MAX 8
#define HU3D_CAMERA_MAX 6

// Layer of a model, HmfModel.layer. Bit 0 marks a model that was made from a display list or a draw hook.
#define HU3D_LAYER_BACK 0 // before the other models
#define HU3D_LAYER_FRONT 2 // after the other models
#define HU3D_LAYER_SORT 4 // among the other models, with a position of its own
#define HU3D_LAYER_SCREEN 6 // once, after all cameras
#define HU3D_LAYER_MASK 6

// Tags of the memory of a model: MODEL_TAG for what only building needs, the one after it for the rest.
#define HU3D_MODEL_TAG(modelId) (10000 + (modelId) * 2)
#define HU3D_MOTION_TAG(motion) ((motion) + 10356)

struct HmfData;

typedef struct {
    /* 0x00 */ u8 vtxNum;
    /* 0x01 */ s8 normal[3];
    /* 0x04 */ s16 vtxNo[4];
    /* 0x0C */ f32 texS[4];
    /* 0x1C */ f32 texT[4];
    /* 0x2C */ u8 vtxMatNo[4];
    /* 0x30 */ s16 matNo;
    /* 0x32 */ s16 texNo;
} HmfObjFace; // size: 0x34

typedef struct {
    /* 0x00 */ s16 matNo;
    /* 0x02 */ s16 tpLvl;
    /* 0x04 */ s16 faceNum;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 nameHash;
    /* 0x0A */ s16 vtxStart;
    /* 0x0C */ s16 vtxNum;
    /* 0x0E */ u16 polyStart;
    /* 0x10 */ u16 polyNum;
    /* 0x12 */ char name[0x1C];
    /* 0x2E */ u8 texNo;
    /* 0x2F */ u8 sortNo;
    /* 0x30 */ char unk30[0x12];
    /* 0x42 */ s16 minX;
    /* 0x44 */ s16 minY;
    /* 0x46 */ s16 minZ;
    /* 0x48 */ s16 maxX;
    /* 0x4A */ s16 maxY;
    /* 0x4C */ s16 maxZ;
    /* 0x4E */ char unk4E[2];
    /* 0x50 */ s32 attr;
    /* 0x54 */ HmfObjFace* faces;
    /* 0x58 */ void *linkHmf;
    /* 0x5C */ s32 firstTex;
    /* 0x60 */ s32 lastTex;
    /* 0x64 */ Gfx *dl;
} HmfObjData;

// One curve of a motion: a value of an object over time.
typedef struct HmfMotionCurve {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 axis;
    /* 0x02 */ u8 interp; // 'I' linear, '#' with tangents
    /* 0x03 */ u8 attr;
    /* 0x04 */ s16 flags; // HMF_CURVE_OFF
    /* 0x06 */ s16 unk06;
    /* 0x08 */ u16 target;
    /* 0x0A */ s16 timeIdx;
    /* 0x0C */ s16 valueIdx;
    /* 0x0E */ s16 count;
} HmfMotionCurve;

// A motion. All times and values are in one table each, the curves point into them.
typedef struct {
    /* 0x00 */ u8 trackNum;
    /* 0x01 */ char unk01[1];
    /* 0x02 */ s16 length;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ HmfMotionCurve **tracks;
    /* 0x0C */ u8 *trackTypes;
    /* 0x10 */ s16 *times;
    /* 0x14 */ f32 *values;
    /* 0x18 */ s32 hookData;
} Hu3DMotionInfo; // sizeof 0x1C

// A prepared motion file. The offsets count from the start of the file.
typedef struct {
    /* 0x00 */ s32 tag;
    /* 0x04 */ s32 size; // without the tag and this field
    /* 0x08 */ char unk08[1];
    /* 0x09 */ u8 trackNum;
    /* 0x0A */ u16 length;
    /* 0x0C */ s32 trackTypesOfs;
    /* 0x10 */ s32 timesOfs;
    /* 0x14 */ s32 valuesOfs;
    /* 0x18 */ s32 trackOfs[1]; // trackNum entries, each leads to a HmfMotionCurve
} Hu3DMotionFile;

// Color animation of a material.
typedef struct {
    /* 0x00 */ s16 materialNo;
    /* 0x02 */ s16 keyNum;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 length;
    /* 0x08 */ u16 *times;
    /* 0x0C */ u8 (*colors)[4];
} HmfColorAnim;

// The color animations of a model.
typedef struct {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 attr; // 1: stopped, 2: starts again at the end
    /* 0x04 */ s16 length;
    /* 0x08 */ f32 time;
    /* 0x0C */ HmfColorAnim entries[16];
} HmfColorMotion; // sizeof 0x10C

// A face of a model that Hu3DModelExplodeSet can move on its own, with its center.
typedef struct {
    /* 0x00 */ u8 vtxNum;
    /* 0x02 */ s16 vtxNo[4];
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 z;
} HmfExplodeGroup; // sizeof 0x18

typedef struct {
    /* 0x00 */ char name[0x1C];
    /* 0x1C */ u8 refCount;
    /* 0x1E */ s16 numColors;
    /* 0x20 */ s16 nameHash; // 0 = free entry
    /* 0x24 */ struct HmfData *file;
    /* 0x28 */ u16 *img;
} HmfPalette; // size: 0x2C

typedef struct {
    /* 0x00 */ char name[0x1C];
    /* 0x1C */ u8 fmt; // G_IM_FMT_*
    /* 0x1D */ u8 siz; // G_IM_SIZ_*
    /* 0x1E */ u8 width;
    /* 0x1F */ u8 height;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 paletteNo; // number of the palette's name in the file
    /* 0x24 */ u16 nameHash; // 0 = free entry
    /* 0x26 */ s16 unk26;
    /* 0x28 */ void *img;
    /* 0x2C */ struct HmfData *file;
    /* 0x30 */ HmfPalette *palette;
} HmfTexEntry; // size: 0x34

// A group: a node that moves its children.
typedef struct {
    /* 0x00 */ s16 childNum;
    /* 0x04 */ Vec basePos;
    /* 0x10 */ Vec baseRot;
    /* 0x1C */ Vec baseScale;
    /* 0x28 */ Vec pos;
    /* 0x34 */ Vec rot;
    /* 0x40 */ Vec scale;
    /* 0x4C */ u8 posDirty;
    /* 0x4D */ u8 rotDirty;
    /* 0x4E */ u8 scaleDirty;
    /* 0x50 */ s16 *children;
    /* 0x54 */ struct HmfData *hmf;
    /* 0x58 */ f32 mtx[4][4];
} HmfNodeData; // size: 0x98

// A node of a skeleton.
typedef struct {
    /* 0x00 */ s16 objNo;
    /* 0x02 */ s16 next;
    /* 0x04 */ s16 child;
    /* 0x08 */ Vec basePos;
    /* 0x14 */ Vec baseRot;
    /* 0x20 */ Vec baseScale;
    /* 0x2C */ Vec pos;
    /* 0x38 */ Vec rot;
    /* 0x44 */ u8 posDirty;
    /* 0x45 */ u8 rotDirty;
    /* 0x48 */ struct HmfData *hmf;
    /* 0x4C */ f32 mtx[4][4];
} HmfHierNode; // size: 0x8C

// How a face uses a texture (0x10 bytes per entry).
typedef struct {
    u8 type;
    u8 wrapS;
    u8 wrapT;
    s8 imgSeg;
    s8 palSeg;
    u8 color[4];
    u8 animNo;
    u8 unkA[2];
    HmfTexEntry *tex;
} HmfTexAttr;

typedef struct {
    /* 0x00 */ u8 no;
    /* 0x01 */ u8 lightR;
    /* 0x02 */ u8 lightG;
    /* 0x03 */ u8 lightB;
    /* 0x04 */ u8 lightA;
    /* 0x05 */ u8 ambR;
    /* 0x06 */ u8 ambG;
    /* 0x07 */ u8 ambB;
    /* 0x08 */ u8 ambA;
    /* 0x09 */ u8 hiliteCol[3];
    /* 0x0C */ u8 attr;
    /* 0x0D */ u8 tpLvl;
} HmfMaterial; // size: 0xE

typedef struct {
    /* 0x00 */ s8 r;
    /* 0x01 */ s8 g;
    /* 0x02 */ s8 b;
    /* 0x03 */ s8 stat;
    /* 0x04 */ s8 dirX;
    /* 0x05 */ s8 dirY;
    /* 0x06 */ s8 dirZ;
    /* 0x07 */ char unk07[1];
    /* 0x08 */ Light light[1]; // one for each light
} HmfLightData;

// A float that is read from the file as an integer.
typedef union HmfFloatBits {
    s32 word;
    f32 single;
} HmfFloatBits;

typedef struct {
    char name[0x1C];
    s16 vtxNum;
    s16 nameHash;
    s16 unk20;
    char unk22[2];
    f32 scale;
    s16 *vtxNo;
    s16 *pos;
    u8 *normal;
} HmfDispData;

typedef struct {
    char name[0x1C];
    s16 nameHash;
    char unk1E[2];
    HmfFloatBits x;
    HmfFloatBits y;
    HmfFloatBits z;
} HmfMapData;

typedef struct {
    s16 unk00;
    s16 frameNum;
    s16 *shapeNo;
} HmfMtnData;

// A camera in a model file. It is given by three of the points of the file.
typedef struct {
    s16 posNo;
    s16 atNo;
    s16 upNo;
    char unk06[2];
    Vec pos;
    Vec at;
    Vec up;
    s32 fov; // the bits of a float, probably the field of view; not read by the game
} HmfCameraData;

// Work of a vertex animation.
typedef struct {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 frame;
    /* 0x04 */ s16 *pos;
    /* 0x08 */ u8 *normal;
    /* 0x0C */ u8 *flags;
} HmfVtxAnimWork; // size: 0x10

typedef struct HmfData {
    /* 0x00 */ u8 sortNo; // microcode that draws the model, also the number of its sort list
    /* 0x01 */ s8 layer;
    /* 0x02 */ char primEnvCol[8];
    /* 0x0A */ u8 drawnF;
    /* 0x0B */ u8 linkNum;
    /* 0x0C */ s8 drawNum;
    /* 0x0E */ s16 memTag;
    /* 0x10 */ s16 objNum;
    /* 0x12 */ s16 texAttrNum;
    /* 0x14 */ s16 srcVtxNum;
    /* 0x16 */ s16 nodeNum;
    /* 0x18 */ s16 vtxNum;
    /* 0x1A */ s16 polyNum;
    /* 0x1C */ s16 faceVtxNum;
    /* 0x1E */ s16 matNum;
    /* 0x20 */ s16 shapeNum;
    /* 0x22 */ s16 shapeMtnNum;
    /* 0x24 */ s16 pointNum;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s16 texAnimNum;
    /* 0x2C */ u8 *file;
    /* 0x30 */ u8 *fileEnd;
    /* 0x34 */ u8 *chunks;
    /* 0x38 */ u8 *gridData;
    /* 0x3C */ Gfx **dispList; // one for each object; for a model with a draw hook or a list of its own, the list itself
    /* 0x40 */ void* vtx;
    /* 0x44 */ Vtx* vtxBuf[4];
    /* 0x54 */ void* srcVtx;
    /* 0x58 */ void *srcNrm;
    /* 0x5C */ HmfVtxAnimWork *vtxAnmWork;
    /* 0x60 */ s16 *vtxMap;
    /* 0x64 */ HmfObjData* objs;
    /* 0x68 */ s16 hierNum;
    /* 0x6A */ char unk6A[2];
    /* 0x6C */ HmfHierNode* hier;
    /* 0x70 */ char unk70[0x14];
    /* 0x84 */ HmfNodeData* nodes;
    /* 0x88 */ HmfTexAttr* texAttrs;
    /* 0x8C */ HmfMaterial* materials;
    /* 0x90 */ Hu3DMotionInfo* motion;
    /* 0x94 */ Hu3DMotionInfo* nextMotion;
    /* 0x98 */ Hu3DMotionInfo* layerMotion;
    /* 0x9C */ HmfColorMotion* colorMotion;
    /* 0xA0 */ void *reflectTex;
    /* 0xA4 */ f32 motionTime;
    /* 0xA8 */ f32 nextMotionTime;
    /* 0xAC */ f32 blendRate;
    /* 0xB0 */ f32 layerMotionTime;
    /* 0xB4 */ HmfExplodeGroup *explodeGroups;
    /* 0xB8 */ HmfDispData *shapes;
    /* 0xBC */ HmfMtnData *shapeMotions;
    /* 0xC0 */ HmfCameraData *camera;
    /* 0xC4 */ HmfMapData *points;
    /* 0xC8 */ u8 *texAnimNo;
    /* 0xCC */ Gfx ***objDl;
    /* 0xD0 */ HmfLightData *light;
    /* 0xD4 */ void (*rotApply)(f32 (*)[4], f32, f32, f32);
    /* 0xD8 */ void (*rotMake)(f32 (*)[4], f32, f32, f32);
    /* 0xDC */ s32 hookData;
} HmfData; // size: 0xE0

typedef struct {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 scale;
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ f32 z;
    /* 0x18 */ f32 dirX;
    /* 0x1C */ f32 dirY;
    /* 0x20 */ f32 dirZ;
    /* 0x24 */ f32 velX;
    /* 0x28 */ f32 velY;
    /* 0x2C */ f32 velZ;
} HmfParticleData; // size: 0x30

typedef struct {
    /* 0x00 */ s16 objNo;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ u16 flags;
    /* 0x08 */ f32 dist;
    /* 0x0C */ f32 distSpeed;
    /* 0x10 */ f32 spread;
    /* 0x14 */ f32 timer;
    /* 0x18 */ void (*updateFunc)(s16);
    /* 0x1C */ Vec origin;
    /* 0x28 */ Vec verts[4];
    /* 0x58 */ HmfParticleData *parts;
} HmfParticle; // size: 0x5C

typedef struct HmfModel {
    /* 0x00 */ s8 layer;
    /* 0x01 */ u8 cameraMask;
    /* 0x02 */ u8 motionNo;
    /* 0x03 */ u8 motionAttr;
    /* 0x04 */ u8 nextMotionNo;
    /* 0x05 */ u8 nextMotionAttr;
    /* 0x06 */ u8 layerMotionNo;
    /* 0x07 */ s8 layerMotionAttr;
    /* 0x08 */ u8 vtxAnmNo;
    /* 0x09 */ u8 lodModelNo;
    /* 0x0A */ u8 hookObjNo;
    /* 0x0C */ s16 blendLength;
    /* 0x0E */ s16 blendTime;
    /* 0x10 */ s16 gridNo;
    /* 0x12 */ char unk12[2];
    /* 0x14 */ f32 lodDistance;
    /* 0x18 */ s32 attr;
    /* 0x1C */ Vec pos;
    /* 0x28 */ Vec rot;
    /* 0x34 */ Vec scale;
    /* 0x40 */ f32 motionTime;
    /* 0x44 */ f32 motionSpeed;
    /* 0x48 */ f32 motionStart; // a looping motion goes on from here
    /* 0x4C */ f32 nextMotionTime;
    /* 0x50 */ f32 nextMotionSpeed;
    /* 0x54 */ f32 nextMotionStart;
    /* 0x58 */ f32 layerMotionTime;
    /* 0x5C */ f32 layerMotionSpeed;
    /* 0x60 */ f32 layerMotionStart;
    /* 0x64 */ HmfData* hmf;
    /* 0x68 */ HmfData* hookHmf;
    /* 0x6C */ HmfData* lodHmf;
    /* 0x70 */ void (*drawHook)(Gfx**, s32, s32);
    /* 0x74 */ f32 mtx[4][4];
    /* 0xB4 */ HmfLightData *light;
    /* 0xB8 */ void *hookData;
    /* 0xBC */ HmfParticle* particle;
} HmfModel; // Size 0xC0

// HmfAnimPlayer.attr, for HmfAnimFlagSet.
#define HMFANIM_ATTR_STOP 1
#define HMFANIM_ATTR_ONCE 2 // stays on the last frame
#define HMFANIM_ATTR_MOTION 4 // goes with the motion of the model, HmfAnimTimeSet, and not by itself

typedef struct HmfAnimPlayer {
    /* 0x00 */ s16 dataNo;
    /* 0x02 */ s16 frameNo;
    /* 0x04 */ s16 bankNo;
    /* 0x06 */ s16 time;
    /* 0x08 */ char unk8[2];
    /* 0x0A */ u8 attr;
    /* 0x0B */ u8 speed;
} HmfAnimPlayer;

typedef struct HmfAnimFrame {
    /* 0x00 */ s16 imageNo;
    /* 0x02 */ s16 time;
    /* 0x04 */ u8 ofsX;
    /* 0x05 */ u8 ofsY;
    /* 0x06 */ u8 flip;
    /* 0x07 */ char unk7;
} HmfAnimFrame;

typedef struct HmfAnimBmp {
    /* 0x00 */ u16 width;
    /* 0x02 */ u16 height;
    /* 0x04 */ s16 centerX;
    /* 0x06 */ s16 centerY;
    /* 0x08 */ u16 colorNum;
    /* 0x0C */ void *palette;
    /* 0x10 */ void *data;
} HmfAnimBmp;

typedef struct HmfAnimBank {
    /* 0x00 */ s16 frameNum;
    /* 0x02 */ s16 totalTime;
    /* 0x04 */ HmfAnimFrame *frames;
} HmfAnimBank;

typedef struct HmfAnimData {
    /* 0x00 */ s16 bmpNum;
    /* 0x02 */ s16 bankNum;
    /* 0x04 */ s16 colorNum;
    /* 0x06 */ s16 flags;
    /* 0x08 */ s16 refCount;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ HmfAnimBmp *images;
    /* 0x10 */ HmfAnimBank *banks;
    /* 0x14 */ void *palette;
} HmfAnimData;

typedef struct Hu3DGrid {
    /* 0x00 */ s32 numX;
    /* 0x04 */ s32 numZ;
    /* 0x08 */ f32 cellW;
    /* 0x0C */ f32 cellD;
    /* 0x10 */ void *hitFaces;
    /* 0x14 */ s16 *objNo;
    /* 0x18 */ s16 *objNo2;
    /* 0x1C */ s16 *objNo3;
    /* 0x20 */ void *cells;
} Hu3DGrid;

typedef struct HmfSortEntry {
    /* 0x00 */ s16 objNo;
    /* 0x02 */ char unk02[0x42];
    /* 0x44 */ Mtx *mtx;
    /* 0x48 */ HmfData *hmf;
    /* 0x4C */ s32 objAttr;
    /* 0x50 */ s32 modelAttr;
    /* 0x54 */ HmfLightData *light;
} HmfSortEntry;

typedef struct HmfSortNode {
    /* 0x00 */ u8 next;
    /* 0x01 */ u8 prev;
    /* 0x02 */ s16 idx;
    /* 0x04 */ f32 dist;
} HmfSortNode;

typedef struct {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 stat;
    /* 0x04 */ s8 dirX;
    /* 0x05 */ s8 dirY;
    /* 0x06 */ s8 dirZ;
} HmfLightParam;

typedef struct {
    /* 0x00 */ s16 maxNo;
    /* 0x02 */ HmfLightParam params[8];
    /* 0x3A */ char unk3A[6];
    /* 0x40 */ Light lights[4][8][8];
} HmfLightWork;

extern HmfModel* HmfModelData;

// Attributes of a sprite model, HmfSprAttrChange.
#define HMFSPR_ATTR_STOP 0x1
#define HMFSPR_ATTR_HOLD 0x2 // stays on the last frame
#define HMFSPR_ATTR_HIDE_END 0x4 // is hidden after the last frame
#define HMFSPR_ATTR_FILTER_MASK 0x18 // texture filter, an index into HmfSprFilterTbl
#define HMFSPR_ATTR_COLOR 0x40 // changes color, HmfSprColorFadeSet and HmfSprColorKeySet
#define HMFSPR_ATTR_ENDED 0x80 // the last frame has been shown
#define HMFSPR_ATTR_NO_ZBUF 0x100

// A sprite that is shown as a model.
typedef struct HmfSprModel {
    /* 0x00 */ s16 model;
    /* 0x02 */ u16 texture;
    /* 0x04 */ s16 frameNo;
    /* 0x06 */ s16 frame;
    /* 0x08 */ s16 time;
    /* 0x0A */ s16 elapsed;
    /* 0x0C */ s16 colorKeyNo;
    /* 0x0E */ s16 colorKeyTime;
    /* 0x10 */ u16 attr;
    /* 0x12 */ u8 alpha;
    /* 0x13 */ u8 r;
    /* 0x14 */ u8 g;
    /* 0x15 */ u8 b;
    /* 0x16 */ u8 startR;
    /* 0x17 */ u8 startG;
    /* 0x18 */ u8 startB;
    /* 0x19 */ u8 startA;
    /* 0x1A */ u8 endR;
    /* 0x1B */ u8 endG;
    /* 0x1C */ u8 endB;
    /* 0x1D */ u8 endA;
    /* 0x1E */ char unk1E[2];
    /* 0x20 */ u8 *colorKeys;
} HmfSprModel; // sizeof 0x24

/// Matrices of a motion, one set for every step frames.
typedef struct HmfBakedMotion {
    /* 0x00 */ s16 length;
    /* 0x02 */ s16 step;
    /* 0x04 */ s16 *mtxNo;
    /* 0x08 */ f32 (*mtx)[4][4];
} HmfBakedMotion;

// The area of a camera: only what is inside is drawn.
typedef struct {
    /* 0x00 */ f32 rot;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 fov;
    /* 0x10 */ f32 len;
    /* 0x14 */ f32 dist;
} HmfGridCone;

typedef struct {
    /* 0x00 */ f32 unk00;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 r;
} HmfGridCircle;

// The faces of a model that a hit function accepted.
typedef struct {
    /* 0x00 */ s16 **faces;
    /* 0x04 */ u16 count;
    /* 0x06 */ u16 index; // next face to read
} HmfHitList;

// Gets the number of vertices of a face, the vertex numbers, the vertices of the model and the position to test.
typedef s32 (*Hu3DAnimHitFunc)();

// src/3D6A0.c
void HuTexInit(void);
void HuTexLoadBmp(HmfData *load);
void HuTexRelease(HmfData *hmf);
HmfTexEntry *HuTexSearchByNum(HmfData *file, s16 nameNum);
HmfTexEntry *HuTexSearchByName(HmfData *hmf, const char *name);
s32 HmfAnimCreate(HmfData *hmf, void *data, s32 bankArg, const char *name);
s16 HmfAnimLink(HmfData *hmf, u16 srcPlayer, s16 bank, const char *name);
s16 HuAnimDataRead(void *fileData);
void HmfAnimFlagSet(s16 player, u8 clearBits, u8 setBits);
void HmfAnimBankSet(s32 player, u8 bank);
void HmfAnimFrameSet(s32 player, u8 frame);
void HmfAnimExec(u16 ticks);
void HmfAnimSpeedSet(s16 player, f32 speed);
void HmfAnimKill(s16 player);
void HuAnimDataRelease(s16 set);
void HmfAnimKill2(s16 player);
void HmfAnimKillAll(void);
void HuTexKillAll(void);
void HuTexSizeGet(const char *name, u16 *out);
void HmfAnimSetSegments(HmfData *hmf);
void HmfAnimHide(HmfData *hmf);
void HmfAnimShow(HmfData *hmf);
s32 HmfMotionTexSetup(HmfData *hmf);
void HmfAnimTimeSet(s16 idx, s16 count);
s32 MgExplanationOvlGet(s16 overlayID);
void HuGfxLoadTile(Gfx **gdl, void *timg, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);
void HuGfxLoadTileEx(Gfx **gdl, void *timg, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt, s32 rtile, s32 tmem);
void HuGfxLoadBlock(Gfx **gdl, void *timg, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);
void HuGfxLoadBlock4b(Gfx **gdl, u8 *timg, s32 fmt, u32 width, u32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);
void HuGfxLoadBlockEx(Gfx **gdl, void *timg, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt, s32 rtile, s32 tmem);
void HuGfxLoadBlock4bEx(Gfx **gdl, u8 *timg, s32 fmt, u32 width, u32 height, s32 uls, s32 ult, s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt, s32 rtile, s32 tmem);
void HuMtx2DSet(f32 (*m)[4], f64 x, f64 y, f64 angle);

// src/2E0D0.c
void Hu3DAnimInit(s16 count);
s16 Hu3DGridCreate(s16 model);
f32 HuAngleWrap(f32 angle);
s32 HuVecNormalizeCheck(Vec *v);
void HuVecFaceNormal(s16 *a, s16 *b, s16 *c, Vec *out);
f32 HuTriSideXZ(f32 x, f32 z, s16 *a, s16 *b);
f32 HuFaceHeightGet(f32 x, f32 y, f32 z, s16 verts[][3], s16 *face);
void Hu3DGridDrawView(HmfGridCone *cam, HmfModel *model);
void Hu3DGridDrawCircle(HmfGridCircle *s, HmfModel *model);
void Hu3DGridKillAll(void);
void Hu3DGridKill(s16 gridNo);
void Hu3DGridHitListInit(HmfHitList *list, u16 max);
void Hu3DGridHitCheck(s16 model, HmfHitList *list, Hu3DAnimHitFunc func, Vec *pos);
s16 *Hu3DGridHitListNext(HmfHitList *list);

// src/1D0B0.c
void GameBootProc(void);
void GameFrameDrawProc(void);
void GameObjProc(void);
void GameAnimProc(void);
void GWPlayerInit(void);
void GWInitSaveData(void);
void HuGfxInit(void **frameBuffers, s32 bufferCount, s32 segment, u64 **stacks, s32 *ucodeTable);
void HuGfxThreadProc(void *unused); // Swap Chain Loop
u8 HuGfxTaskQueue(void *dispList, u16 ucode, s32 flags, OSMesgQueue *doneQueue, s32 doneMsg);
void HuGfxFrameBufferSet(void **pool, u16 size, u16 segment);
void HuGfxStackSet(u64 **threadStacks); // Set gThreadStacks
void HuGfxFrameRetraceSet(u32 minRetraces);
void Hmfload(HmfData *hmf, void *fileData, s32 flags);
void HmfFree(HmfData *hmf);
s16 HmfRecordIndexFind(void *unused, s16 recordId);
u8 *HmfChunkFind(s32 tag, void *start, void *end);
u8 *HmfChunkNext(void *sizePtr);
s16 HmfStringGet(HmfData *hmf, void *out, s16 index);
s16 HmfStringHash(const char *name);

// src/274D0.c
void HmfLightInit(void);
void func_80026994_27594(void);
void HmfLightExec(s16 camNo);
void HmfLightLocalExec(HmfLightData *modelLight);
void HmfLightReset(void);
void HmfLightMaxSet(s16 num);
void HmfLightStatSet(s16 lightNo, u8 clear, u8 set);
void HmfLightColorSet(s16 lightNo, u8 r, u8 g, u8 b);
void HmfLightDirSet(s16 lightNo, f32 x, f32 y, f32 z);
void HuMemInit(HuAllocFunc malloc, HuFreeFunc free);
void *HuMemAlloc(s32 size);
void *HuMemAllocTag(s32 size, s16 tag);
void HuMemFree(void *data);
void HuMemBlockFree(HuMallocHeader *block);
void HuMemFreeAllWithTag(s16 tag);
void HuMemDelayedFree(void *data);
void HuMemDelayedFreeAllWithTag(s16 tag);
void HuMemSetDirty(void);
void HuMemFreeAll(void);
void HuMemCleanUp(void);
void HuMemSetTag(void *data, s16 tag);
void Hu3DInit(void *allocFunc, void *freeFunc, u16 vtxBufNum, u16 gfxBufNum, u16 mtxBufNum, u8 frameNum);
s16 Hu3DModelCreate(u8 *data, u32 attr);
s32 Hu3DModelLink(s16 linkMdlId);
s32 Hu3DDisplayListModelCreate(s32 attr, void *dl, s32 mode);
void Hu3DModelLayerSet(s16 id, u8 layerBits);
s32 Hu3DHookFuncCreate(s32 arg0, void (*arg1)(Gfx **, s32, s32), u8 arg2);
void Hu3DModelKill(s16 id);
void Hu3DModelAllKill(void);
void Hu3DExec(OSMesgQueue *doneQueue, u16 frames);
void Hu3DReset(void);
void Hu3DFrameBufferClear(u32 colorBuffer, u32 depthBuffer);
void Hu3DBackClearSet(u8 index);
void Hu3DModelPosSet(s16 idx, f32 x, f32 y, f32 z);
void Hu3DModelPosGet(s16 idx, Vec *pos);
void Hu3DModelRotSet(s16 idx, f32 x, f32 y, f32 z);
void Hu3DModelScaleSet(s16 idx, f32 x, f32 y, f32 z);
void Hu3DModelAttrChange(s16 modelId, s32 mask, s32 attr);
void HmfModelObjAttrSet(s16 idx, s32 clearBits, s32 setBits);
void Hu3DModelRemakeStatic(s16 modelId);
s32 Hu3DModelDynamicFree(s16 modelId);
void Hu3DMotionCopy(s16 modelId, s16 srcId);
void Hu3DMotionShiftSet(s16 modelId, s16 motion, s16 start, s16 blendTime, s16 attr);
void Hu3DMotionTimeSet(s16 modelId, f32 time);
f32 Hu3DMotionTimeGet(s16 modelId);
f32 Hu3DModelMotionMaxTimeGet(s16 modelId);
s16 Hu3DModelMotionGet(s16 modelId);
f32 Hu3DMotionShiftTimeGet(s16 idx);
void Hu3DMotionAttrChange(s16 modelId, s16 mask, s16 attr);
void Hu3DModelCameraSet(s16 modelId, s16 mask);
s16 Hu3DModelCameraGet(s16 modelId);
void Hu3DModelTaskModeSet(s16 modelId, u32 attr);
void Hu3DMotionShiftStartSet(s16 modelId, f32 start);
void Hu3DMotionSpeedSet(s16 modelId, f32 speed);
void Hu3DModelVtxBufferCopy(s16 modelId);
void Hu3DModelVtxBlend(s16 idx, s16 other, f32 t);
void Hu3DModelObjVtxBlendEx(s16 modelId, s16 otherId, f32 t, const char *name0, const char *name1, s32 copyRest);
void *Hu3DModelObjGroupGet(s16 model, const char *name);
void Hu3DModelExplodeSet(s16 modelId, f32 shrink, f32 spread, s32 type);
void Hu3DModelTexReplace(s16 modelId, const char *oldName, const char *newName);
void Hu3DModelTexScrollSet(s16 modelId, f32 du, f32 dv, s32 w, s32 h);
void Hu3DModelObjTexScrollSet(s16 modelId, f32 du, f32 dv, u16 w, u16 h, const char *name, u8 reset);
void Hu3DModelObjVtxColorSet(s16 modelId, const char *objName, u8 r, u8 g, u8 b, u8 reset);
void Hu3DModelFaceReverse(s16 modelId);
void Hu3DMotionOverlaySet(s16 modelId, s16 motion, s16 attr);
void Hu3DMotionOverlayClear(s16 modelId);
void Hu3DFogSet(s32 fogMin, s32 fogMax, s32 r, s32 g, u8 b);
void Hu3DModelHookSet(s16 modelId, s16 parentId, const char *name);
void Hu3DMotionNext(HmfModel *model, u16 speed);
s32 Hu3DMotionCreate(void *data, s32 flags);
void Hu3DMotionSet(s16 modelId, s16 motion);
f32 Hu3DMotionMaxTimeGet(s16 motion);
void Hu3DBGColorSet(s32 r, s32 g, s32 b);
void Hu3DModelLodSet(s16 modelId, s16 nearId, f32 distance);
void Hu3DClipRatioSet(s32 index);
void Hu3DModelPrimColorSet(s16 modelId, u8 r, u8 g, u8 b, u8 a);
void Hu3DModelEnvColorSet(s16 modelId, u8 r, u8 g, u8 b, u8 a);
void Hu3DModelColorSet(s16 modelId, u8 r, u8 g, u8 b, u8 a);
void Hu3DLayerHookSet(s16 slot, void *func);
void Hu3DModelTPLvlSet(s16 modelId, u8 alpha);
void Hu3DModelColorChangeInit(s16 modelId);
void Hu3DModelLightCreate(s16 modelId, u8 type);
void Hu3DModelLightColorSet(s16 modelId, u8 r, u8 g, u8 b);
void Hu3DModelLightDirSet(s16 modelId, f32 x, f32 y, f32 z);
void Hu3DModelFaceFlagSet(s16 modelId);
void Hu3DMotionClear(s16 modelId);

// src/30560.c
void Hu3DGfxInit(HuAllocFunc malloc, HuFreeFunc free, u16 vtxBufNum, u16 gfxBufNum, u16 mtxBufNum, u8 frameNum);
void Hu3DFrameBufferSwap(void);
void Hu3DSortListInit(void);
void Hu3DModelBuild(HmfData *hmf);
s32 Hu3DModelRebuild(HmfData *hmf);
void Hu3DObjReplaceByName(HmfData *hmf, const char *name, HmfData *other);
void Hu3DModelDraw(HmfData *hmf, f32 (*arg1)[4], f32 (*arg2)[4]);
void Hu3DMtxCopy(f32 (*dst)[4], f32 (*src)[4]);
void Hu3DObjQueue(HmfData *hmf, s16 objIdx, Mtx *mtx, f32 mtxF[4][4]);
Gfx *Hu3DSortListDraw(s16 camera, Gfx *setup, Gfx *init);
s16 Hu3DObjIndexGet(HmfData *hmf, const char *name);
void Hu3DModelMtxUpdate(HmfData *hmf);
void Hu3DMotionInit(void);
s32 Hu3DMotionEntry(void *data, HmfData *hmf);
s32 Hu3DMotionFileEntry(void *data);
void Hu3DMotionKill(s16 motion);
void Hu3DMotionAllKill(void);
void Hu3DMotionExec(HmfData *hmf, f32 time, Hu3DMotionInfo *anim, s32 reset);
s32 Hu3DMotionColorExec(HmfData *hmf);
f32 Hu3DMotionTimeNext(Hu3DMotionInfo *motion, u16 flags, f32 cur, f32 start, f32 speed);
void Hu3DMotionTimeReset(HmfData *hmf);
void Hu3DMotionTrackOff(s16 modelId, s16 motion, const char *objName, s16 type, s16 axis);
void Hu3DMotionTrackOn(s16 modelId, s16 motion, const char *objName, s16 type, s16 axis);
s32 HuVtxAnmCreate(void *file, u8 *data);
void HuVtxAnmKill(s32 no);
void HuVtxAnmKillAll(void);
void HuVtxAnmExec(HmfModel *model, f32 frame);

extern s16 Hu3DMotSpeedScale; // factor for the speed of all motions
extern f32 Hu3DExplodeSpinAngle;
extern u32 Hu3DTexLineBytes;
extern s16 Hu3DCamNum;
extern s32 Hu3DModelAttrCur;
extern void *currFrameBuffer;
extern Light *Hu3DLightP;
extern u8 HmfLoadExtAttrF;
extern u8 Hu3DClipRatioIdx;
extern s16 Hu3DFogMax;
extern HmfSortEntry *Hu3DSortEntryTbl;
extern OSThread swapChainThread;
extern s16 MTXBufNum;
extern u8 HmfLoadFlags;
extern u32 Hu3DTexLoadSiz;
extern u16 Hu3DLayerModelCur;
extern u32 Hu3DTexLoadIncr;
extern u8 Hu3DCameraNo;
extern u8 Hu3DFogColB;
extern s16 Hu3DMallocTag; // tag for the memory of the model that is being loaded
extern u8 Hu3DSortCameraNo; // the microcode that the last task for the graphics was built for, not a camera
extern u8 Hu3DFogF;
extern u64 *gThread3Stack;
extern u8 Hu3DFogColR;
extern s32 *gUCodeAddresses;
extern u8 Hu3DFilterMode;
extern Hu3DGrid *Hu3DGridTbl;
extern s16 Hu3DMtxStackNo;
extern HmfAnimPlayer *HmfAnimTbl;
extern s16 HuBootPadNo;
extern Mtx *MTXBuf;
extern HmfTexEntry *HuTexTbl;
extern Gfx *gMainGfxPos;
extern Gfx *Hu3DGfxStart;
extern u32 Hu3DTexLoadShift;
extern u8 Hu3DBufNo;
extern HmfSortNode *Hu3DSortList[];
extern s32 Hu3DFrameCnt;
extern u16 Hu3DInitF;
extern HmfAnimData *HuAnimDataTbl;
extern u8 Hu3DFogColG;
extern f32 Hu3DAmbColScale;
extern u16 Hu3DModelMemTag;
extern HuAudSettings HuAudConfig;
extern f32 Hu3DMatColScale;
extern f32 Hu3DMtxStack[][4][4];
extern u32 Hu3DTexSizBytes;
extern s16 Hu3DSortListNumTbl[];
extern s16 Hu3DFogMin;
extern HmfLightWork *Hu3DLightWork;

#endif
