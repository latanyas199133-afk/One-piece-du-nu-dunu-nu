#!/usr/bin/env sh
set -eu
ROOT="$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)"
CXX="${CXX:-c++}"
FLAGS="-std=c++23 -Wall -Wextra -Wpedantic -Werror"

"$CXX" $FLAGS "$ROOT/tests/ship_deck_model_test.cpp" -o "${TMPDIR:-/tmp}/grand-adventure-deck-tests"
"${TMPDIR:-/tmp}/grand-adventure-deck-tests"

"$CXX" $FLAGS "$ROOT/tests/ship_interaction_test.cpp" -o "${TMPDIR:-/tmp}/grand-adventure-interaction-tests"
"${TMPDIR:-/tmp}/grand-adventure-interaction-tests"

"$CXX" $FLAGS "$ROOT/tests/ship_touch_input_test.cpp" -o "${TMPDIR:-/tmp}/grand-adventure-touch-tests"
"${TMPDIR:-/tmp}/grand-adventure-touch-tests"

"$CXX" $FLAGS "$ROOT/tests/ship_deck_frame_test.cpp" -o "${TMPDIR:-/tmp}/grand-adventure-frame-tests"
"${TMPDIR:-/tmp}/grand-adventure-frame-tests"

"$CXX" $FLAGS "$ROOT/tests/touch_ownership_test.cpp" -o "${TMPDIR:-/tmp}/grand-adventure-touch-ownership-tests"
"${TMPDIR:-/tmp}/grand-adventure-touch-ownership-tests"

"$CXX" $FLAGS "$ROOT/tests/sailing_model_test.cpp" -o "${TMPDIR:-/tmp}/grand-adventure-sailing-tests"
"${TMPDIR:-/tmp}/grand-adventure-sailing-tests"

"$CXX" $FLAGS "$ROOT/tests/voyage_map_test.cpp" -o "${TMPDIR:-/tmp}/grand-adventure-voyage-tests"
"${TMPDIR:-/tmp}/grand-adventure-voyage-tests"

"$CXX" $FLAGS "$ROOT/tests/island_model_test.cpp" -o "${TMPDIR:-/tmp}/grand-adventure-island-tests"
"${TMPDIR:-/tmp}/grand-adventure-island-tests"

printf '%s\n' 'Ship-deck, sailing, and island logic tests: PASS (72 scenarios across 8 test programs)'
