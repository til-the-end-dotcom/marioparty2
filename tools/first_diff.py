#!/usr/bin/env python3
"""Shows where the last build differs from the original ROM, by function or data symbol.

Usage: python3 tools/first_diff.py [-c COUNT]

It reads the linker maps of build/ and expected/build/ (the correct build that install.sh keeps). Symbols that changed their size are
listed first: everything behind them has moved, so the other differences say little until the size is right again.
"""
import argparse
import re
import sys

BASE_ROM = "baserom.us.z64"
MY_ROM = "build/marioparty2.z64"
MY_MAP = "build/marioparty2.map"
EXPECTED_MAP = "expected/build/marioparty2.map"

SECTION = re.compile(r"\s0x([0-9a-f]+)\s+0x([0-9a-f]+) load address 0x([0-9a-f]+)$")
OBJECT = re.compile(r"^ (\.\w+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+) build/(\S+)\.o$")
SYMBOL = re.compile(r"^\s+0x([0-9a-f]+)\s+([A-Za-z_][\w.]*)$")


def read_map(path):
    """List of (ROM address, end address in the ROM, symbol, source file), sorted by address."""
    symbols = []
    start = size = rom = 0
    source = "?"
    with open(path) as f:
        for line in f:
            line = line.rstrip()
            if m := SECTION.search(line):
                start, size, rom = (int(x, 16) for x in m.groups())
                if "_bss" in line or line.startswith(" "):  # a section without data in the ROM, or its name on the line before
                    size = 0
            elif m := OBJECT.search(line):
                source = m.group(4)
                offset = int(m.group(2), 16) - start
                if m.group(1) == ".rodata" and 0 <= offset < size and int(m.group(3), 16) > 0:
                    # Numbers, strings and jump tables of a C file have no symbols of their own.
                    symbols.append((rom + offset, rom + size, "constants of the file", source))
            elif m := SYMBOL.match(line):
                offset = int(m.group(1), 16) - start
                if 0 <= offset < size and not m.group(2).endswith(".NON_MATCHING"):
                    symbols.append((rom + offset, rom + size, m.group(2), source))
    symbols.sort(key=lambda s: s[0])
    return [
        (at, min(end, nxt[0]) if nxt[0] > at else end, name, src)
        for (at, end, name, src), nxt in zip(symbols, symbols[1:] + [(0,)])
    ]


def main():
    parser = argparse.ArgumentParser(description="Show where the last build differs from the original ROM.")
    parser.add_argument("-c", "--count", type=int, default=5, help="list this many symbols (default: 5)")
    count = parser.parse_args().count

    try:
        with open(BASE_ROM, "rb") as f:
            base = f.read()
        with open(MY_ROM, "rb") as f:
            mine = f.read()
        symbols = read_map(MY_MAP)
        expected = {(name, source): end - at for at, end, name, source in read_map(EXPECTED_MAP)}
    except FileNotFoundError as e:
        sys.exit(f"{e.filename} is missing. Run ./install.sh once, then tools/build.sh after each change.")

    if mine == base:
        print("No differences.")
        return

    resized = [s for s in symbols if s[1] - s[0] != expected.get(s[2:], s[1] - s[0])]
    for at, end, name, source in resized[:count]:
        print(f"{name} ({source}): {end - at:#x} bytes, was {expected[name, source]:#x}")
    if not resized:
        # The checksum in the header (0x10 to 0x17) follows from everything else.
        changed = [s for s in symbols if s[0] >= 0x1000 and mine[s[0]:s[1]] != base[s[0]:s[1]]]
        for at, end, name, source in changed[:count]:
            words = [i for i in range(at, end, 4) if mine[i:i + 4] != base[i:i + 4]]
            print(f"{name} ({source}): different words: {len(words)}, first at {words[0]:#x} in the ROM")
        if not changed:
            print("The ROMs differ outside of every known symbol.")
    sys.exit(1)


if __name__ == "__main__":
    main()
