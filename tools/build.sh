#!/usr/bin/env bash
# Builds the ROM and compares it with the original.
#   --splat  first split the ROM again, after a change to symbol_addrs*.txt or marioparty2.yaml
#   --clean  the same, from scratch
set -euo pipefail

repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$repo_root"

if [[ -f "venv/bin/activate" ]]; then
    # Project build tools expect the repository virtualenv when it is available.
    # shellcheck disable=SC1091
    source "venv/bin/activate"
fi

splat=0
for arg in "$@"; do
    case "$arg" in
        --clean)
            make distclean
            # --clean implies a full regeneration, so behave like --splat.
            splat=1
            ;;
        --splat)
            splat=1
            ;;
        *)
            echo "Unknown argument: $arg" >&2
            exit 1
            ;;
    esac
done

if [[ "$splat" -eq 1 ]]; then
    make setup
fi

# GCC 2.7.2's own cpp fails on Windows drives (/mnt/c), so use tools/host_cpp/cpp for that step.
CC_ARG="CC=COMPILER_PATH=tools/host_cpp:tools/gcc_2.7.2 tools/gcc_2.7.2/gcc"
make -j"$(nproc)" COMPARE=0 "$CC_ARG"

# Compare here and not in the Makefile, which skips it when there is nothing to build.
if cmp -s baserom.us.z64 build/marioparty2.z64; then
    echo "OK"
else
    echo "The build succeeded, but did not match the base ROM. This is expected if you are making changes to the game."
    echo "python3 tools/first_diff.py shows where it differs."
    exit 1
fi
