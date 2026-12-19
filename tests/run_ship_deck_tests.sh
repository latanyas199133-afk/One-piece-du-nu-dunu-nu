#!/usr/bin/env sh
set -eu
ROOT="$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)"
CXX="${CXX:-c++}"
OUT="${TMPDIR:-/tmp}/grand-adventure-ship-deck-tests"
"$CXX" -std=c++23 -Wall -Wextra -Wpedantic -Werror \
    "$ROOT/tests/ship_deck_model_test.cpp" -o "$OUT"
"$OUT"
printf '%s\n' 'Ship-deck model tests: PASS (5 scenarios)'
