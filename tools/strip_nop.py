#!/usr/bin/env python3
"""
Delete the blank line(s) that follow a reorder-restore pair:

    .set    macro          <- kept
    .set    reorder        <- kept
                           <- removed
                           <- removed

mark_calls() then adds a blank line behind some calls. Nothing else is touched.

Usage: strip_nop.py [--quiet] file.s [file.s ...]

With --quiet, print nothing.
"""
import sys


def code(line):
    """The line with comments and surrounding whitespace removed."""
    return line.split("#")[0].strip()


def words(line):
    return code(line).split()


def strip(lines):
    out = []
    removed = 0
    i = 0
    n = len(lines)
    while i < n:
        out.append(lines[i])
        if (words(lines[i]) == [".set", "reorder"]
                and i >= 1 and words(lines[i - 1]) == [".set", "macro"]):
            i += 1
            while i < n and not code(lines[i]):
                i += 1
                removed += 1
            continue
        i += 1
    return out, removed


def mark_calls(lines):
    """Add a blank line behind a call whose delay slot is filled by the assembler when the instruction in front of the
    call is a multiply. The assembler then puts its multiply fix in front of a multiply that follows the call."""
    out = []
    after_mul = False
    reorder = True
    for line in lines:
        out.append(line)
        w = words(line)
        if not w or w[0].endswith(":"):
            continue
        if w[0] == ".set":
            if w[1] in ("reorder", "noreorder"):
                reorder = w[1] == "reorder"
            continue
        if w[0] == "jal" and reorder and after_mul:
            out.append("\n")
        after_mul = w[0] in ("mul.s", "mul.d")
    return out


def main(argv):
    quiet = "--quiet" in argv
    paths = [arg for arg in argv if arg != "--quiet"]
    for path in paths:
        with open(path) as f:
            lines = f.readlines()
        out, removed = strip(lines)
        out = mark_calls(out)
        if out != lines:
            with open(path, "w") as f:
                f.writelines(out)
        if not quiet:
            print("%s: %d blank line(s) removed" % (path, removed))


if __name__ == "__main__":
    main(sys.argv[1:])