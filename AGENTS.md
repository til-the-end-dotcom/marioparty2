# Working on this repository

Mario Party 2 (US, Nintendo 64) as C code that builds the original ROM, byte for byte. Every function of the game is C. The work now is
to make the code clearer without changing what it compiles to.

Read [docs/code_guide.md](docs/code_guide.md) for how the game works, and [docs/overlays.md](docs/overlays.md) to find a minigame, board or screen.

## Rules

1. **The ROM stays identical.** Work is done only when `tools/build.sh` ends with `OK`. If the task is to change the game itself, say so clearly
   and keep the change out of the matching branch.
2. **Never commit, upload or quote the ROM** or anything taken from it: `baserom.us.z64`, `asm/`, `assets/`, `build/`, `expected/`. They
   are in `.gitignore`. Don't use `git add -f`.
3. **Plain C only.** No inline assembly, no `register` pins, no `volatile` tricks, no `if (1)` or other code that is only there to steer the compiler.
4. **Don't change the compilers, their options or the version of splat** to make a difference go away.
5. **Don't edit `asm/`, `assets/` or `marioparty2.ld`.** They are made from the ROM and are overwritten.
6. **Don't fix the original game's mistakes.** They are part of the ROM. Say in a comment what is wrong.
7. **Don't guess.** If the purpose of something is not clear from the code, keep its `unk` name or say so in the comment.

## Commands

| Command | What it does |
| --- | --- |
| `./install.sh "/path/to/rom.z64"` | Once per clone: installs everything, builds, and keeps the correct build in `expected/`. The user has to supply the ROM: never look for one online |
| `tools/build.sh` | Builds what has changed and compares the ROM. Takes seconds. Ends with `OK`, or with an error if the ROM differs |
| `tools/build.sh --splat` | The same after a change to `symbol_addrs*.txt` or `marioparty2.yaml`. Takes about a minute |
| `python3 tools/first_diff.py` | After a build that differs: names the functions that differ. Fix those with another size first |
| `. venv/bin/activate && python3 diff.py -o FUNCTION \| cat` | Compares the assembly of one function, the original on the left. Needs `expected/` |

Without a ROM nothing can be built or checked. In that case say that your change is not tested.

## Common tasks

**Rename a function or global.** Search for the name in `src/`, `include/` and `symbol_addrs*.txt`, and replace it as a whole word in all of them.
Then run `tools/build.sh --splat`. The files are split by area: `symbol_addrs.txt` and `_part1` have the shared code, `_part2` overlays 01 to 0F
and 3D to 4A, `_part3` 10 to 34, `_part4` the others.

**Add a name to `symbol_addrs_partN.txt`.** All overlays share the same addresses, so a line needs the segment, which is the folder name without
`ovl_XX_`. Functions of overlays also need the ROM address:

    toadInTheBox_OvlEntry = 0x80102800; // type:func rom:0x1E89B0 segment:ToadInTheBox

**Name a struct field or a local variable.** Change it in the header or file, and build. The order and the types have to stay.

**Rename or split a file.** Change the `subsegments` in `marioparty2.yaml` too, and the lists in the `Makefile`, which choose compiler and options by
file name.

**Replace a number by a name.** Look for an existing constant first: `include/enums.h`, `include/game/ovlno.h`, `mgno.h`, `sysflag.h`, `hmfman.h`,
`object.h`, `audio.h`.

## Traps

- **The same code exists several times.** Look for copies and change them all: the boards (3E, 41, 43, 45, 47, 49), their duels (3F, 42,
  44, 46, 48, 4A), the coaster worlds (64 to 6C), the rules screens (5F and 60) and the board endings (4F and 50).
- **An identical ROM does not prove that a name, type or comment is right.** Check what the code does with the value.
- **Small rewrites change the output.** The compiler is GCC 2.7.2 with `-O1`. The order of declarations, `s16` instead of `s32`, a value stored in a
  variable first, or `for` instead of `while` can all matter. Change one thing at a time and build.
- **A missing prototype changes the code** at the call. The build shows warnings: look for `implicit declaration`.
- **C89:** declare variables at the start of a block. `//` comments are fine.
- **Two compilers.** The math library and the 64DD library are built with IDO 5.3 (`IDO_OBJECTS` and `LEO_OBJECTS` in the `Makefile`), some
  libraries with `-O2` or `-O3`.
- **`extern` tables have their values in `asm/data/`**, not in C. Don't write down values that you have not looked up there.
- **`GOTO-REVIEW` and `NO-EFFECT-REVIEW`** mark places that look wrong but were needed for an identical ROM. The comment says what was tried.
  Try a cleaner form if you like, keep it only if the build says `OK`, and then remove the mark. Don't add new ones without asking.
- **`// Unused in the game:`** marks code that is in the ROM but has no effect. It has to stay.
- **`expected/` must be a correct build.** Only run `tools/make_expected.sh` after `OK`.

## Style

- Order in a file: comment about the file, includes, macros, structs, globals, function declarations, functions.
- Reuse existing types, macros and names: search `include/` before you add one. What only one overlay uses goes into that overlay's file or
  `include/overlays/ovl_XX.h`.
- Use struct fields, not pointers with offsets. Keep the offset comments (`/* 0x1C */`) in structs correct.
- Prefer a normal `for`, `while` or `switch` over anything clever.
- Comments are short and say what the code is for. Don't repeat the line in words.

## Names

| What | Pattern | Example |
| --- | --- | --- |
| Shared code | Prefix of its system, then thing and verb | `MBPlayerCoinAdd`, `Hu3DModelPosSet`, `MgPlayerMain` |
| Function or global of one overlay | Overlay name in camelCase, underscore, PascalCase | `toadInTheBox_GameMain` |
| Boards | `mb1_` to `mb6_`, events of spaces `mb1ev_` to `mb6ev_` | `mb1ev_TrainRideMain` |
| First function of an overlay | `..._OvlEntry` | `toadInTheBox_OvlEntry` |
| Struct types | PascalCase | `BoxPlayer` |
| Fields and local variables | camelCase | `playerNo` |
| Enums and macros | CAPITALS | `TOAD_GAME_PLAY` |

Existing Mario Party 2 names stay, even if Mario Party 3 calls the same function something else. The other name goes into the comment:
`// Mario Party 3: HuAudSeqPlay`. The word list is in the [guide to the code](docs/code_guide.md#reading-the-names).

## Before you finish

1. `tools/build.sh` (with `--splat` if you changed names) ends with `OK`.
2. `git status` shows only files that you meant to change.
3. Say what you checked, and what you did not.
