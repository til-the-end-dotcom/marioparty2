#!/usr/bin/env bash
# Gets a fresh clone ready and builds the ROM once:
#
#     ./install.sh "/path/to/Mario Party 2 (USA).z64"
#
# Needs Debian or Ubuntu on an x86-64 PC (WSL 2 on Windows works too) and an internet connection. It is safe to run again:
# it skips what is installed and builds from scratch. Without a path it uses the baserom.us.z64 that is already in the repository's folder.
set -euo pipefail

SHA1=166eda1c05670d337e2c3f15a5db528ae1e5d6e3
IDO_VERSION=v1.2
IDO_DIR=tools/ido_recomp/linux/5.3
LOG=install.log

fail() { echo "ERROR: $*" >&2; exit 1; }
rom_ok() { echo "$SHA1  $1" | sha1sum --status -c - 2>/dev/null; }

rom=""
[ $# -eq 0 ] || rom="$(realpath -- "$1")"
cd "$(dirname "${BASH_SOURCE[0]}")"

[ "$(uname -s)-$(uname -m)" = Linux-x86_64 ] || fail "the original compiler only runs on x86-64 Linux (on Windows: inside WSL 2)."
[ -n "$rom" ] || [ -f baserom.us.z64 ] || fail "give the path of your own US ROM: ./install.sh \"/path/to/rom.z64\""
[ -z "$rom" ] || [ -f "$rom" ] || fail "no such file: $rom"

echo "1/5 System packages"
have_packages() {
    for tool in mips-linux-gnu-as gcc make curl git; do command -v "$tool" >/dev/null || return 1; done
    python3 -c 'import ensurepip' 2>/dev/null
}
: > "$LOG"
if ! have_packages; then
    command -v apt-get >/dev/null || fail "install these yourself, then run this again: MIPS binutils (mips-linux-gnu-as), gcc, make, curl, git, Python 3 with venv"
    sudo=""; [ "$(id -u)" = 0 ] || sudo=sudo
    { $sudo apt-get update && $sudo apt-get install -y binutils-mips-linux-gnu gcc make curl git python3-venv; } >> "$LOG" 2>&1 ||
        fail "could not install the packages, see $LOG"
fi

echo "2/5 ROM"
if [ -n "$rom" ]; then
    # Dumps come in three byte orders. The first byte tells which one, and the result is always .z64 order.
    python3 - "$rom" baserom.tmp <<'PY'
import sys
data = bytearray(open(sys.argv[1], "rb").read())
if len(data) % 4 == 0:
    if data[:1] == b"\x37":    # .v64: every two bytes swapped
        data[0::2], data[1::2] = data[1::2], data[0::2]
    elif data[:1] == b"\x40":  # .n64: every four bytes reversed
        data[0::4], data[1::4], data[2::4], data[3::4] = data[3::4], data[2::4], data[1::4], data[0::4]
open(sys.argv[2], "wb").write(data)
PY
    rom_ok baserom.tmp || { rm -f baserom.tmp; fail "this is not the US version of Mario Party 2 (expected SHA-1 $SHA1)."; }
    mv baserom.tmp baserom.us.z64
fi
rom_ok baserom.us.z64 || fail "baserom.us.z64 is not the US version of Mario Party 2 (expected SHA-1 $SHA1)."

echo "3/5 Python packages"
[ -x venv/bin/pip ] || python3 -m venv --clear venv
venv/bin/pip install -r requirements.txt >> "$LOG" 2>&1 || fail "could not install the Python packages, see $LOG"

echo "4/5 IDO 5.3, the second compiler"
if [ ! -x "$IDO_DIR/cc" ]; then
    mkdir -p "$IDO_DIR"
    curl -fsSL "https://github.com/decompals/ido-static-recomp/releases/download/$IDO_VERSION/ido-5.3-recomp-linux.tar.gz" | tar xz -C "$IDO_DIR"
fi

echo "5/5 Splitting the ROM and building (one to a few minutes)"
tools/build.sh --clean >> "$LOG" 2>&1 || { tail -n 20 "$LOG" >&2; fail "the build failed, see $LOG"; }
sh tools/make_expected.sh  # the correct build, which diff.py and tools/first_diff.py compare with
echo "OK: build/marioparty2.z64 is identical to your ROM. After a change, run tools/build.sh"
