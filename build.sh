#!/usr/bin/env bash
# Build script for lol_sim — compiles C++ core with pybind11 bindings
# Works on NixOS without cmake (uses g++ directly)

set -e

BASE="$(cd "$(dirname "$0")" && pwd)"

# Find tools in nix-store
GPP=$(find /nix/store -maxdepth 3 -name g++ -type f 2>/dev/null | head -1)
PYBIND_INC=$(find /nix/store -maxdepth 4 -path "*/include/pybind11/pybind11.h" 2>/dev/null | head -1 | sed 's|/pybind11/pybind11.h||')
PYTHON_INC=$(find /nix/store -maxdepth 3 -name Python.h -path "*python3.11*" 2>/dev/null | head -1 | sed 's|/Python.h||')

if [ -z "$GPP" ]; then echo "ERROR: g++ not found"; exit 1; fi
if [ -z "$PYBIND_INC" ]; then echo "ERROR: pybind11 headers not found"; exit 1; fi
if [ -z "$PYTHON_INC" ]; then echo "ERROR: Python.h not found"; exit 1; fi

echo "g++:       $GPP"
echo "pybind11:  $PYBIND_INC"
echo "python:    $PYTHON_INC"

mkdir -p "$BASE/build"

SRC_FILES=(
    "$BASE/src/Champion.cpp"
    "$BASE/src/Item.cpp"
    "$BASE/src/Rune.cpp"
    "$BASE/src/CombatSimulator.cpp"
    "$BASE/src/bindings.cpp"
)

echo "Compiling..."
"$GPP" -std=c++17 -shared -fPIC -O2 \
    -I"$PYBIND_INC" \
    -I"$PYTHON_INC" \
    -I"$BASE/include" \
    "${SRC_FILES[@]}" \
    -o "$BASE/build/lol_sim_core.so" \
    -Wl,-rpath,"$(dirname "$PYTHON_INC")"

echo "Done: $BASE/build/lol_sim_core.so ($(stat -c%s "$BASE/build/lol_sim_core.so") bytes)"