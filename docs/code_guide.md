# Guide to the code

This guide explains how Mario Party 2 is put together, and where to look for what. Each source file also starts with a comment that says
what is in it, and nearly every function has a line above it that says what it does.

- [Where things are](#where-things-are)
- [From power-on to the first screen](#from-power-on-to-the-first-screen)
- [Overlays](#overlays)
- [Building blocks](#building-blocks)
- [A minigame from start to end](#a-minigame-from-start-to-end)
- [A turn on a board](#a-turn-on-a-board)
- [I want to change...](#i-want-to-change)
- [Reading the names](#reading-the-names)

## Where things are

| Place | What is there |
| --- | --- |
| `src/*.c` | The code that is always in memory: the engine, the code shared by all minigames, and the rules of the boards |
| `src/overlays/` | One folder for each minigame, board and screen ([list](overlays.md)) |
| `include/game/`, `include/engine/` | Types, constants and functions of the shared code |
| `include/overlays/` | Types of single overlays |
| `include/PR/` | Nintendo's library (libultra) |
| `symbol_addrs*.txt`, `marioparty2.yaml` | Names with their addresses, and which part of the ROM belongs to which file |
| `asm/`, `assets/`, `build/` | Made on your computer from your ROM. They are not in the repository |

Most file names are the place of the code in the ROM, in hexadecimal: `src/46250.c` begins at 0x46250. The original names are not known.
In `src/`, the numbers also tell you what kind of code it is:

| Files in `src/` | Contents |
| --- | --- |
| `1060.c` to `3D6A0.c` | Physics of the minigames, sound driver, controllers, cameras, 3D models |
| `41B20.c` to `692F0.c` | Boards |
| `69950.c` to `8FBB0.c` | Messages in minigames, Mini-Game Coaster, sound, sprites, text windows, transitions |
| `936F0.c` to `B8FC0.c` | Libraries: libultra, 64DD disk drive, Hudson's math, C library. You rarely need these |

**Tables.** The code is C, but many tables with fixed values are not yet. C code sees them as `extern`, and the values are in
`asm/data/` after setup. To find one, search there for its name: `grep -rn -A5 'dlabel mbItemPriceTbl' asm/data`.

## From power-on to the first screen

1. `ultraMain` in `src/1060.c` starts the game thread, `HuMainThread` in `src/415E0.c`. It sets up memory, graphics and controllers.
2. `GameBootProc` in `src/1D0B0.c` starts the processes that run in every frame, and calls the first overlay: the logos.
3. Every second screen refresh, 30 times a second, `HuMainThread` lets all processes run once. One of them runs `omMain` in
   `src/objmain.c`, which updates every object and changes overlays.

After the logos come the title screen, the main menu, the choices before a game, and then a board or Mini-Game Land.

## Overlays

The memory is too small for the whole game, so the shared code stays loaded, and one *overlay* at a time is loaded next to it: a
minigame, a board or a screen. There are 116, numbered 0x00 to 0x73. `include/game/ovlno.h` has a name for each number.

- They all load to the same address, 0x80102800, so one overlay can never call a function of another.
- The game starts an overlay by calling its first function, the one at 0x80102800. Its name usually ends in `_OvlEntry`.
- Overlays call each other like functions, with a history of who called whom:

| Function (`src/objmain.c`) | What it does |
| --- | --- |
| `omOvlCallEx(overlay, event, stat)` | Goes to an overlay and remembers it in the history |
| `omOvlGotoEx(overlay, event, stat)` | Goes to an overlay without changing the history |
| `omOvlReturnEx(level)` | Goes back `level` steps in the history |
| `omOvlHisChg(level, overlay, event, stat)` | Changes an entry of the history, so that a return leads somewhere else |

`event` is a number for the new overlay (`omovlevtno` there). Overlays with several ways in have a small `ovl_XX_entrypoint.c` that picks the start
function by this number. `stat` holds the `OM_OVLSTAT_` flags for things such as the reverb and whether START pauses.

The change happens in `omMain`: it removes the models, sprites, objects and processes of the old overlay, then loads the new one. What has to
survive is kept in the shared code, mainly in `GwSystem` (board, turn, chosen minigame), `gPlayers` (the four players) and the flags of
`include/game/sysflag.h`.

## Building blocks

| For | Look at | Typical calls |
| --- | --- | --- |
| Objects: something with a position, models and a function that runs every frame | `game/object.h`, `src/objmain.c` | `omAddObj`, `omSetTra`, `omDelObj` |
| Processes: a function that can wait in the middle and go on in a later frame | `process.h`, `src/game/process.c` | `omAddPrcObj`, `HuPrcVSleep`, `HuPrcSleep` |
| Memory | `src/274D0.c`, `mallocblock.c`, `malloctemp.c` | `HuMemAllocTag` |
| Files from the cartridge | `game/data.h`, `src/data.c` | `DataRead`, `DataClose` |
| 3D models and motions | `game/hmfman.h`, `src/274D0.c`, `30560.c` | `ModelRead`, `Hu3DModelPosSet`, `Hu3DMotionSet` |
| Cameras | `game/camera.h`, `src/20C70.c`, `7AA60.c` | `Hu3DCamInit`, `omOutView` (uses `CRot`, `CZoom`, `Center`) |
| 2D pictures | `game/sprite.h`, `game/esprite.h`, `src/80230.c`, `1AE60.c` | `espFileLoad`, `SprPosSet` |
| Text windows | `game/window.h`, `src/84FF0.c` | `HuWinCreate`, `HuWinMesSet` |
| Music and sound effects | `game/audio.h`, `src/79F90.c` | `PlayMusic`, `HuAudFXPlay` |
| Controllers | `engine/input.h`, `src/79F90.c` | `HuPadBtnDown`, `HuPadBtn`, `HuPadStkX` |
| Fades between screens | `game/wipe.h`, `src/8FBB0.c` | `InitFadeIn`, `InitFadeOut`, `WipeStatGet` |
| Things that are remembered (unlocked, played, records) | `game/save.h`, `src/68990.c` | `_CheckFlag`, `_SetFlag` |

The two ideas to know first:

- An **object** is good for things that do a little in every frame. Its function gets the object and usually has a `switch` over a state.
- A **process** is good for a scene. It reads from top to bottom, and `HuPrcVSleep()` means "go on in the next frame".

A **file number** such as `0x340009` has two parts: directory 0x34 and file 9 of the archive `mainfs`. A **message number** such as `0x66D` is
the place of a text in `strings`. The texts are not in the source code.

## A minigame from start to end

*Toad in the Box* (`src/overlays/ovl_24_ToadInTheBox/1E89B0.c`) is a good first example: one file, and built like most others.

1. Somebody chooses the minigame and stores its number in `GwSystem.chosenMinigameIndex`. On a board that is `MBMgCallExec` in
   `src/4ABB0.c`. The number is one higher than in `include/game/mgno.h`, so that 0 can mean "none".
2. An overlay with the rules comes first: 5F for numbers up to 29, 60 for the others. It finds the overlay of the minigame in the table
   `mgInfoTbl`, starts it, and puts the results screen into the history (`inst_GameStart`).
3. `toadInTheBox_OvlEntry` sets up camera and light and creates the objects.
4. `toadInTheBox_GameMain` runs in every frame and holds the rules. It goes through the phases `TOAD_GAME_INTRO`, `TOAD_GAME_PLAY`,
   `TOAD_GAME_WINNER` or `TOAD_GAME_DRAW`, and `TOAD_GAME_EXIT`. Each player, box and floor has a function of its own.
5. At the end it calls `omOvlReturnEx(1)`. Because of step 2, this leads to the results (overlay 70, or 6F for battles), and then back to the
   board.

What minigames share is in `src/1060.c` (walking, collisions, carried items), `B6E0.c` (jump, punch, ground pound), `C8E0.c` (setup) and
`69950.c` (START, FINISH and the timer). The functions start with `Mg` or `GMes`. Not every minigame uses the shared player: many move
their figures themselves.

A computer player is one with the flag `PLAYER_IS_CPU` in `gPlayers[i].flags`. Each minigame has its own code for them, often
in functions with `Com` in the name. `gPlayers[i].cpu_difficulty` is the level.

## A turn on a board

Between a board and everything that it calls stands overlay 3D. A board, a minigame or a scene always returns to it, and
it calls the next one from a list. `MBOvlCall` adds to that list, `MBOvlCallExec` takes the last entry off. When the list is empty, the board itself is next.

The turn is one long process, `MBMain` in `src/63670.c`. For each player:

1. Item and dice: `src/4D660.c` and `src/46250.c`.
2. Walking, one space per round of a loop: `src/57150.c`. The board can step in on every space, for a gate, the star or a shop.
3. The space the player stops on: duel, Bowser, Chance Time, item minigame, battle, bank and so on.
4. After the fourth player, `MBMgCallCreate` picks the minigame by the colors of the players.

When something needs another overlay, `MBMain` notes in `mbGameMode` where it was and the board is left. Afterwards the board is loaded again and
`MBMain` jumps back to that point. That is why it has labels such as `step9`.

Shared and separate parts:

- The shared code of all boards has the prefix `MB` and is in `src/41B20.c` to `src/692F0.c`.
- Each board overlay has its spaces' events, and **its own copy** of star, bank, item shop, Boo and gates. A change to the shop, for
  example, has to be made in six files. The prefixes are `mb1_` to `mb6_`, and `mb1ev_` to `mb6ev_` for events of spaces.
- A board connects its events to spaces with `MBMasuEventTblAdd`, and its scenes for the items with `MBItemHookSet`. In Western Land both
  happen in `mb1_BoardCreate` and `mb1_ObjectSetup`, which are good places to start reading.

## I want to change...

| What | Where |
| --- | --- |
| Time, points or speed in a minigame | The `#define`s and tables at the top of its file, then its `..._GameMain` or `..._Main` |
| How the computer plays a minigame | Functions with `Com` in the name, or a search for `PLAYER_IS_CPU` in its folder |
| What the dice can show | `sMBDiceValDecide` in `src/46250.c` |
| What an item does | `src/4D660.c` (`MBItem...Exec`), and the board's hooks for the scene |
| Price of an item | The table `mbItemPriceTbl`, still data (see [Tables](#where-things-are)) |
| Which minigame is picked | `src/4ABB0.c` |
| Coins of a player | `MBPlayerCoinAdd` in `src/5B9B0.c` |
| The last five turns | `src/overlays/ovl_40_Last5Turns/`, and `FLAG_LAST_TURNS` for the effect |
| Bonus stars | `src/overlays/ovl_52_BoardResult/` |
| The main menu | `src/overlays/ovl_5B_ModeSelect/` |
| Prices in Woody's shop | `src/overlays/ovl_5C_MinigameLand/398050.c` |

If a change makes code longer or shorter, everything behind it in the ROM moves. The build handles that, but how the game runs after such a
change has not been tested yet.

## Reading the names

Names come from the community's work on Mario Party 2 and 3 and from Hudson's other games. Some words are Japanese:

| In a name | Meaning |
| --- | --- |
| `Hu`, `Hu3D`, `Hmf` | Hudson's engine; `Hmf` is the format of the 3D models |
| `om` | Object manager |
| `Mg`, `GMes` | Shared code of the minigames; their messages |
| `MB`, `mb`, `sMB` | Board; `sMB` is only used inside its file |
| `Masu` | Space on a board |
| `Kettou` | Duel |
| `Koopa`, `MiniKoopa`, `KSuit` | Bowser, Baby Bowser (Koopa Kid), Bowser Suit |
| `Teresa` | Boo |
| `Kuribo` | Goomba |
| `Majin` | The genie of the Magic Lamp |
| `Kakusi` | Hidden |
| `Kinoko` | Mushroom |
| `Com` | Computer player |
| `Tbl`, `No`, `Num`, `F` at the end | Table, number (which one), count (how many), flag (yes or no) |
| `Create`, `Kill` | Make and remove something |
| `unk_1C` | Unknown: a field at offset 0x1C whose purpose is not clear yet |

Comments such as `// Mario Party 3: HuAudSeqPlay` give the name that the same function has in the
[Mario Party 3 decompilation](https://github.com/mariopartyrd/marioparty3).
