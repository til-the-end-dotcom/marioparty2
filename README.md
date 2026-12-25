# Mario Party 2 decompilation

This is the US version of Mario Party 2 (Nintendo 64) as readable C code. Built with the original compilers, it gives a ROM that is
identical to the original game, byte for byte.

Every function of the game itself is C, with names and comments. The entry point and 42 small library routines stay in
assembly, because they were written that way (for example `setjmp` and the exception handler).

**The game is not in this repository.** To build it you need your own copy of the US ROM. Please don't upload ROMs here, also not in
issues or pull requests.

## Build it

You need an x86-64 PC with Ubuntu or Debian. On Windows, use Ubuntu inside [WSL 2](https://learn.microsoft.com/windows/wsl/install).
Get this repository, then run one command in its folder with the path of your ROM:

```bash
./install.sh "/path/to/Mario Party 2 (USA).z64"
```

It installs what is missing (it may ask for your password), checks the ROM, takes the graphics and sounds from it, and builds the game.
This takes a few minutes, and ends with:

```
OK: build/marioparty2.z64 is identical to your ROM. After a change, run tools/build.sh
```

`.z64`, `.n64` and `.v64` files all work. If something fails, the reason is in `install.log`.

## Change it

Edit the C code, then build again:

```bash
tools/build.sh
```

- `OK` means that the ROM is still identical to the original.
- "The build succeeded, but did not match the base ROM" is what you want if you changed the game. Your version is `build/marioparty2.z64`.

This repository keeps the original game, so a pull request has to end with `OK`. Better names, comments and cleaner code are welcome.

## Find your way

| Read | For |
| --- | --- |
| [docs/code_guide.md](docs/code_guide.md) | How the game works and where things are |
| [docs/overlays.md](docs/overlays.md) | Every minigame, board and screen with its folder |
| [AGENTS.md](AGENTS.md) | Rules, tools and known traps, for people and AI assistants who change the code |

## Known limits

- Many tables of numbers, such as the prices of the items, are still taken from the ROM as data and are not C yet.
- Graphics, text and music are taken from the ROM as whole blocks. There are no tools here yet to edit them.
- A few places look odd because nothing else gives the same ROM. They are marked `GOTO-REVIEW` and `NO-EFFECT-REVIEW`.

## Credits

This project started from [mariopartyrd/marioparty2](https://github.com/mariopartyrd/marioparty2) and uses the work of the
[Mario Party 3 decompilation](https://github.com/mariopartyrd/marioparty3). It is made by fans, and has no connection to Nintendo or Hudson Soft.
