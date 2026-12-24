/*
 * Small helpers: loading models, motions and animations from the data archive, random numbers, loading
 * an overlay, and setting the scissor and viewport.
 *
 * Mario Party 3: src/util.c.
 */
#include "common.h"
#include "engine/pad.h"
#include "rom.h"
#include "game/effect.h"

// The linker script gives the addresses of every overlay under these names.
#define OVERLAY_DECL(name)                                                  \
    extern u8 name##_ROM_START[], name##_ROM_END[], name##_VRAM[],          \
        name##_TEXT_START[], name##_TEXT_END[], name##_DATA_START[],        \
        name##_RODATA_END[], name##_BSS_START[], name##_BSS_END[];
#define OVERLAY(name)                                                       \
    { name##_ROM_START, name##_ROM_END, name##_VRAM,                        \
      name##_TEXT_START, name##_TEXT_END, name##_DATA_START,                \
      name##_RODATA_END, name##_BSS_START, name##_BSS_END }

typedef struct OverlayTable {
    /* 0x00 */ u8 *romStart;
    /* 0x04 */ u8 *romEnd;
    /* 0x08 */ u8 *vramStart;
    /* 0x0C */ u8 *textVramStart;
    /* 0x10 */ u8 *textVramEnd;
    /* 0x14 */ u8 *dataVramStart;
    /* 0x18 */ u8 *dataVramEnd;
    /* 0x1C */ u8 *bssVramStart;
    /* 0x20 */ u8 *bssVramEnd;
} OverlayTable; // sizeof 0x24

OVERLAY_DECL(Debug)
OVERLAY_DECL(BowserSlots)
OVERLAY_DECL(RollOutTheBarrels)
OVERLAY_DECL(CoffinCongestion)
OVERLAY_DECL(HammerSlammer)
OVERLAY_DECL(GiveMeABrake)
OVERLAY_DECL(MalletGoRound)
OVERLAY_DECL(GrabBag)
OVERLAY_DECL(LavaTileIsle)
OVERLAY_DECL(BumperBalloonCars)
OVERLAY_DECL(RakinEmIn)
OVERLAY_DECL(DayAtTheRaces)
OVERLAY_DECL(HotRopeJump)
OVERLAY_DECL(HotBobOmb)
OVERLAY_DECL(BowlOver)
OVERLAY_DECL(RainbowRun)
OVERLAY_DECL(CraneGame)
OVERLAY_DECL(MoveToTheMusic)
OVERLAY_DECL(BobOmbBarrage)
OVERLAY_DECL(LookAway)
OVERLAY_DECL(ShockDropOrRoll)
OVERLAY_DECL(LightsOut)
OVERLAY_DECL(FiletRelay)
OVERLAY_DECL(Archerival)
OVERLAY_DECL(ToadBandstand)
OVERLAY_DECL(BobsledRun)
OVERLAY_DECL(HandcarHavoc)
OVERLAY_DECL(BalloonBurst)
OVERLAY_DECL(SkyPilots)
OVERLAY_DECL(SpeedHockey)
OVERLAY_DECL(CakeFactory)
OVERLAY_DECL(DungeonDash)
OVERLAY_DECL(MagnetCarta)
OVERLAY_DECL(FaceLift)
OVERLAY_DECL(ShellShocked)
OVERLAY_DECL(CrazyCutters)
OVERLAY_DECL(ToadInTheBox)
OVERLAY_DECL(MechaMarathon)
OVERLAY_DECL(RollCall)
OVERLAY_DECL(AbandonShip)
OVERLAY_DECL(PlatformPeril)
OVERLAY_DECL(TotemPolePound)
OVERLAY_DECL(BumperBalls)
OVERLAY_DECL(BombsAway)
OVERLAY_DECL(TipsyTourney)
OVERLAY_DECL(HoneycombHavoc)
OVERLAY_DECL(HexagonHeat)
OVERLAY_DECL(SkateboardScamper)
OVERLAY_DECL(SlotCarDerby)
OVERLAY_DECL(ShyGuySays)
OVERLAY_DECL(SneakNSnore)
OVERLAY_DECL(DriversEd)
OVERLAY_DECL(ChanceTime)
OVERLAY_DECL(LooneyLumberjacks)
OVERLAY_DECL(DizzyDancing)
OVERLAY_DECL(TileDriver)
OVERLAY_DECL(QuicksandCache)
OVERLAY_DECL(BowsersBigBlast)
OVERLAY_DECL(TorpedoTargets)
OVERLAY_DECL(DestructionDuet)
OVERLAY_DECL(DeepSeaSalvage)
OVERLAY_DECL(BoardStart)
OVERLAY_DECL(WesternLand)
OVERLAY_DECL(DesertDuel)
OVERLAY_DECL(Last5Turns)
OVERLAY_DECL(PirateLand)
OVERLAY_DECL(PirateDuel)
OVERLAY_DECL(HorrorLand)
OVERLAY_DECL(HorrorDuel)
OVERLAY_DECL(SpaceLand)
OVERLAY_DECL(SpaceDuel)
OVERLAY_DECL(MysteryLand)
OVERLAY_DECL(MysteryDuel)
OVERLAY_DECL(BowserLand)
OVERLAY_DECL(BowserDuel)
OVERLAY_DECL(MinigameStadium)
OVERLAY_DECL(RulesLandBoard)
OVERLAY_DECL(RulesLand)
OVERLAY_DECL(BattleMode)
OVERLAY_DECL(BoardEnding1)
OVERLAY_DECL(BoardEnding2)
OVERLAY_DECL(BoardResult2)
OVERLAY_DECL(BoardResult)
OVERLAY_DECL(BowserSpace)
OVERLAY_DECL(MagicLamp)
OVERLAY_DECL(BoardOpening)
OVERLAY_DECL(CharacterTest)
OVERLAY_DECL(BootLogos)
OVERLAY_DECL(MinigameParkSetup)
OVERLAY_DECL(SaveTest)
OVERLAY_DECL(SaveError)
OVERLAY_DECL(ModeSelect)
OVERLAY_DECL(MinigameLand)
OVERLAY_DECL(MinigamePark)
OVERLAY_DECL(MinigameEnter)
OVERLAY_DECL(Instructions)
OVERLAY_DECL(Instructions2)
OVERLAY_DECL(Ending)
OVERLAY_DECL(TitleScreenAndIntro)
OVERLAY_DECL(CoasterBoot)
OVERLAY_DECL(CoasterWorld1)
OVERLAY_DECL(CoasterWorld2)
OVERLAY_DECL(CoasterWorld3)
OVERLAY_DECL(CoasterWorld4)
OVERLAY_DECL(CoasterWorld5)
OVERLAY_DECL(CoasterWorld6)
OVERLAY_DECL(CoasterWorld7)
OVERLAY_DECL(CoasterWorld8)
OVERLAY_DECL(CoasterWorld9)
OVERLAY_DECL(FinalMinigameCoaster)
OVERLAY_DECL(MinigameCoaster)
OVERLAY_DECL(BattleResults)
OVERLAY_DECL(Results)
OVERLAY_DECL(MsgTest)
OVERLAY_DECL(Credits)
OVERLAY_DECL(SelMenu)

u8 padAllocNum = 0; // controllers that PadNumAlloc has given out

// The overlays, in the order of the numbers in game/ovlno.h.
OverlayTable _ovltbl[] = {
    OVERLAY(Debug), // 0x00
    OVERLAY(BowserSlots), // 0x01
    OVERLAY(RollOutTheBarrels), // 0x02
    OVERLAY(CoffinCongestion), // 0x03
    OVERLAY(HammerSlammer), // 0x04
    OVERLAY(GiveMeABrake), // 0x05
    OVERLAY(MalletGoRound), // 0x06
    OVERLAY(GrabBag), // 0x07
    OVERLAY(LavaTileIsle), // 0x08
    OVERLAY(BumperBalloonCars), // 0x09
    OVERLAY(RakinEmIn), // 0x0A
    OVERLAY(DayAtTheRaces), // 0x0B
    OVERLAY(HotRopeJump), // 0x0C
    OVERLAY(HotBobOmb), // 0x0D
    OVERLAY(BowlOver), // 0x0E
    OVERLAY(RainbowRun), // 0x0F
    OVERLAY(CraneGame), // 0x10
    OVERLAY(MoveToTheMusic), // 0x11
    OVERLAY(BobOmbBarrage), // 0x12
    OVERLAY(LookAway), // 0x13
    OVERLAY(ShockDropOrRoll), // 0x14
    OVERLAY(LightsOut), // 0x15
    OVERLAY(FiletRelay), // 0x16
    OVERLAY(Archerival), // 0x17
    OVERLAY(ToadBandstand), // 0x18
    OVERLAY(BobsledRun), // 0x19
    OVERLAY(HandcarHavoc), // 0x1A
    OVERLAY(BalloonBurst), // 0x1B
    OVERLAY(SkyPilots), // 0x1C
    OVERLAY(SpeedHockey), // 0x1D
    OVERLAY(CakeFactory), // 0x1E
    OVERLAY(DungeonDash), // 0x1F
    OVERLAY(MagnetCarta), // 0x20
    OVERLAY(FaceLift), // 0x21
    OVERLAY(ShellShocked), // 0x22
    OVERLAY(CrazyCutters), // 0x23
    OVERLAY(ToadInTheBox), // 0x24
    OVERLAY(MechaMarathon), // 0x25
    OVERLAY(RollCall), // 0x26
    OVERLAY(AbandonShip), // 0x27
    OVERLAY(PlatformPeril), // 0x28
    OVERLAY(TotemPolePound), // 0x29
    OVERLAY(BumperBalls), // 0x2A
    OVERLAY(BombsAway), // 0x2B
    OVERLAY(TipsyTourney), // 0x2C
    OVERLAY(HoneycombHavoc), // 0x2D
    OVERLAY(HexagonHeat), // 0x2E
    OVERLAY(SkateboardScamper), // 0x2F
    OVERLAY(SlotCarDerby), // 0x30
    OVERLAY(ShyGuySays), // 0x31
    OVERLAY(SneakNSnore), // 0x32
    OVERLAY(DriversEd), // 0x33
    OVERLAY(ChanceTime), // 0x34
    OVERLAY(LooneyLumberjacks), // 0x35
    OVERLAY(DizzyDancing), // 0x36
    OVERLAY(TileDriver), // 0x37
    OVERLAY(QuicksandCache), // 0x38
    OVERLAY(BowsersBigBlast), // 0x39
    OVERLAY(TorpedoTargets), // 0x3A
    OVERLAY(DestructionDuet), // 0x3B
    OVERLAY(DeepSeaSalvage), // 0x3C
    OVERLAY(BoardStart), // 0x3D
    OVERLAY(WesternLand), // 0x3E
    OVERLAY(DesertDuel), // 0x3F
    OVERLAY(Last5Turns), // 0x40
    OVERLAY(PirateLand), // 0x41
    OVERLAY(PirateDuel), // 0x42
    OVERLAY(HorrorLand), // 0x43
    OVERLAY(HorrorDuel), // 0x44
    OVERLAY(SpaceLand), // 0x45
    OVERLAY(SpaceDuel), // 0x46
    OVERLAY(MysteryLand), // 0x47
    OVERLAY(MysteryDuel), // 0x48
    OVERLAY(BowserLand), // 0x49
    OVERLAY(BowserDuel), // 0x4A
    OVERLAY(MinigameStadium), // 0x4B
    OVERLAY(RulesLandBoard), // 0x4C
    OVERLAY(RulesLand), // 0x4D
    OVERLAY(BattleMode), // 0x4E
    OVERLAY(BoardEnding1), // 0x4F
    OVERLAY(BoardEnding2), // 0x50
    OVERLAY(BoardResult2), // 0x51
    OVERLAY(BoardResult), // 0x52
    OVERLAY(BowserSpace), // 0x53
    OVERLAY(MagicLamp), // 0x54
    OVERLAY(BoardOpening), // 0x55
    OVERLAY(CharacterTest), // 0x56
    OVERLAY(BootLogos), // 0x57
    OVERLAY(MinigameParkSetup), // 0x58
    OVERLAY(SaveTest), // 0x59
    OVERLAY(SaveError), // 0x5A
    OVERLAY(ModeSelect), // 0x5B
    OVERLAY(MinigameLand), // 0x5C
    OVERLAY(MinigamePark), // 0x5D
    OVERLAY(MinigameEnter), // 0x5E
    OVERLAY(Instructions), // 0x5F
    OVERLAY(Instructions2), // 0x60
    OVERLAY(Ending), // 0x61
    OVERLAY(TitleScreenAndIntro), // 0x62
    OVERLAY(CoasterBoot), // 0x63
    OVERLAY(CoasterWorld1), // 0x64
    OVERLAY(CoasterWorld2), // 0x65
    OVERLAY(CoasterWorld3), // 0x66
    OVERLAY(CoasterWorld4), // 0x67
    OVERLAY(CoasterWorld5), // 0x68
    OVERLAY(CoasterWorld6), // 0x69
    OVERLAY(CoasterWorld7), // 0x6A
    OVERLAY(CoasterWorld8), // 0x6B
    OVERLAY(CoasterWorld9), // 0x6C
    OVERLAY(FinalMinigameCoaster), // 0x6D
    OVERLAY(MinigameCoaster), // 0x6E
    OVERLAY(BattleResults), // 0x6F
    OVERLAY(Results), // 0x70
    OVERLAY(MsgTest), // 0x71
    OVERLAY(Credits), // 0x72
    OVERLAY(SelMenu), // 0x73
};

// Viewport and scissor of each camera.
Vec HuViewportScaleTbl[6] = {
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
};
Vec HuViewportTransTbl[6] = {
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
    { 640.0f, 480.0f, 511.0f },
};
RectF HuScissorTbl[6] = {
    { 0.0f, 0.0f, 320.0f, 240.0f },
    { 0.0f, 0.0f, 320.0f, 240.0f },
    { 0.0f, 0.0f, 320.0f, 240.0f },
    { 0.0f, 0.0f, 320.0f, 240.0f },
    { 0.0f, 0.0f, 320.0f, 240.0f },
};

u32 rnd_seed = 0xD9ED;

// Reads a file from the data archive and creates a 3D model from it with the given flags.
u16 ModelRead(s32 dataNum, s32 attr) {
    return Hu3DModelCreate(DataRead(dataNum), attr);
}

// Identical to ModelRead.
u16 ModelRead2(s32 dataNum, s32 attr) {
    return Hu3DModelCreate(DataRead(dataNum), attr);
}

// Identical to ModelRead.
u16 ModelRead3(s32 dataNum, s32 attr) {
    return Hu3DModelCreate(DataRead(dataNum), attr);
}

// Creates a motion from a data file, as a model without its vertices and faces. Used for motion files (see MotionRead).
s16 MotionModelRead(s32 dataNum) {
    return Hu3DModelCreate(DataRead(dataNum), 0x1D);
}

// Linear congruential random number, 0-255.
u8 rand8(void) {
    rnd_seed = rnd_seed * 0x41C64E6D + 0x3039;
    return ((rnd_seed + 1) >> 16);
}

// copies in an overlay and clears bss region.
void OvlLoad(s32 overlayIndex) {
    u8* romStart;
    u8* romEnd;
    u8* bssStart;
    u8* bssEnd;
    u8* curBssAddr;
    
    romStart = _ovltbl[overlayIndex].romStart;
    romEnd = _ovltbl[overlayIndex].romEnd;
    bssStart = _ovltbl[overlayIndex].bssVramStart;
    bssEnd = _ovltbl[overlayIndex].bssVramEnd;
    
    HuRomDmaCodeRead(romStart, _ovltbl[overlayIndex].vramStart, romEnd - romStart);
    curBssAddr = bssStart;
    while (bssStart < bssEnd) {
        *curBssAddr++ = 0;
        bssStart++;
    }
    
    padAllocNum = 0;
}

// Stores and applies a camera's scissor rectangle.
void ScissorSet(u8 camIndex, f32 x1, f32 y1, f32 x2, f32 y2) {
    HuScissorTbl[camIndex].x1 = x1;
    HuScissorTbl[camIndex].y1 = y1;
    HuScissorTbl[camIndex].x2 = x2;
    HuScissorTbl[camIndex].y2 = y2;
    CameraScissorSet(camIndex, &HuScissorTbl[camIndex]);
}

// Stores and applies a camera's viewport scale and translation.
void ViewportSet(u8 camIndex, f32 scaleX, f32 scaleY, f32 scaleZ, f32 transX, f32 transY, f32 transZ) {
    HuViewportScaleTbl[camIndex].x = scaleX;
    HuViewportScaleTbl[camIndex].y = scaleY;
    HuViewportScaleTbl[camIndex].z = scaleZ;

    HuViewportTransTbl[camIndex].x = transX;
    HuViewportTransTbl[camIndex].y = transY;
    HuViewportTransTbl[camIndex].z = transZ;

    CameraViewportSet(camIndex, &HuViewportScaleTbl[camIndex], &HuViewportTransTbl[camIndex]);
}

// Loads a motion file into the given slot of an object's motion list.
void MotionRead(omObjData *obj, u16 index, s32 dataNum) {
    s16 motion;

    motion = MotionModelRead(dataNum);
    if ((motion >= 0)) {
        obj->motion[index] = motion;
    }
}

// Hands out controller numbers in order. Returns -1 when all connected controllers are taken. The count restarts when an overlay is loaded.
s8 PadNumAlloc(void) {
    s8 padNo;

    if (gNumOfControllers > padAllocNum) {
        padNo = padAllocNum++;
    } else {
        padNo = -1;
    }
    return padNo;
}

// Creates a sprite model from a data file, then frees the file.
u16 SprModelRead(s32 dataNum, s32 attr, s32 spriteNo) {
    u16 model;
    void* data;

    data = DataRead(dataNum);
    model = HmfSprModelCreate(data, attr, spriteNo);
    HuMemMemoryFreePerm(data);
    return model;
}

// Creates an animation from a data file, then frees the file.
s16 HmfAnimRead(HmfData *hmf, s32 dataNum, const char *name) {
    s32 anim;
    void* data;

    data = DataRead(dataNum);
    anim = HmfAnimCreate(hmf, data, 0, name);
    HuMemMemoryFreePerm(data);
    return anim;
}
