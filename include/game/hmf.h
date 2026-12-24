#ifndef _GAME_HMF_H
#define _GAME_HMF_H

// The format of a model file (HMF). A file is a row of chunks, each with a tag of four letters, that
// HmfChunkFind looks up. Most chunks are lists of records whose first byte gives the type.

#define HMF_TAG_VTX1 0x56545831 // vertices
#define HMF_TAG_FAC1 0x46414331 // faces
#define HMF_TAG_OBJ1 0x4F424A31 // objects, groups, named points and cameras
#define HMF_TAG_MAT1 0x4D415431 // materials
#define HMF_TAG_COL1 0x434F4C31 // colors
#define HMF_TAG_ATR1 0x41545231 // textures and how they repeat
#define HMF_TAG_BMP1 0x424D5031 // pictures of the textures
#define HMF_TAG_PAL1 0x50414C31 // palettes
#define HMF_TAG_MTN1 0x4D544E31 // motions
#define HMF_TAG_STRG 0x53545247 // names
#define HMF_TAG_MAP1 0x4D415031 // map
#define HMF_TAG_MODE 0x4D4F4445 // settings of the model
#define HMF_TAG_SKL1 0x534B4C31 // skeleton
#define HMF_TAG_DISP 0x44495350 // finished display lists

// Types of the records in OBJ1.
enum {
    HMF_OBJ_SKELETON = 0x10,
    HMF_OBJ_MESH = 0x3A,
    HMF_OBJ_GROUP = 0x3D,
    HMF_OBJ_CAMERA = 0x5D,
    HMF_OBJ_POINT = 0x61
};

// How a texture in ATR1 is mixed with the material.
enum {
    HMF_TEX_DECAL = 0x29,
    HMF_TEX_MODULATE = 0x2A,
    HMF_TEX_BLEND = 0x2B // with a color of its own
};

// How a texture goes on outside of its picture. Anything else is mirrored.
enum {
    HMF_WRAP_REPEAT = 0x2D,
    HMF_WRAP_CLAMP = 0x2E
};

// Type of the DISP chunks that are read: a shape of some of the vertices.
#define HMF_DISP_SHAPE 0x43

// Types of the records in FAC1. Anything else is a line.
enum {
    HMF_FACE_TRIANGLE = 0x16,
    HMF_FACE_QUAD = 0x35
};

// What a track in MTN1 moves.
enum {
    HMF_TRACK_COLOR = 8,
    HMF_TRACK_SHAPE = 0xA,
    HMF_TRACK_GROUP = 0xD,
    HMF_TRACK_SKELETON = 'N'
};

// Which value a track sets.
enum {
    HMF_CHANNEL_POS = 0x17,
    HMF_CHANNEL_SCALE = 0x1B,
    HMF_CHANNEL_ROT = 0x4C,
    HMF_CHANNEL_SKL_POS = 0x4F
};

#define HMF_AXIS_X 'E'
#define HMF_AXIS_Y 'F'
#define HMF_AXIS_Z 'G'

#define HMF_INTERP_LINEAR 'I'
#define HMF_INTERP_BEZIER '#' // with tangents

#define HMF_CURVE_OFF 0x8000 // HmfMotionCurve.flags, Hu3DMotionTrackOff

#endif
