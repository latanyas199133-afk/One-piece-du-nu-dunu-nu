# Development Progress

Last reviewed: 2026-12-19

## Current verified state

- [x] Repository initialized on `main`.
- [x] Geode CMake project scaffold exists.
- [x] `mod.json` manifest exists.
- [x] Minimal Geode entry point exists in `src/main.cpp`.
- [x] Offline-first architecture and first ship-deck slice are documented.
- [x] Engine-independent ship-deck movement/bounds model implemented in `src/ship/DeckModel.hpp`.
- [x] Engine-independent proximity interaction model implemented in `src/ship/Interaction.hpp`.
- [x] Ten deterministic logic scenarios pass across two C++ test programs using `sh tests/run_ship_deck_tests.sh`.
- [ ] Geode SDK/toolchain configured and Android arm64 build verified.
- [ ] Ship-deck scene implemented and connected to Geometry Dash.
- [ ] Player input wired to the movement model.
- [ ] Interaction prompt rendered in-game and action connected to a real object.
- [ ] Target-device install and gameplay playtest completed.

## Active milestone: ship-deck prototype

Player-visible outcome: enter a ship deck, move around, be constrained by deck boundaries, and interact with one clearly marked object.

Acceptance checks:
1. The area opens without network access.
2. Movement responds to supported input.
3. The player remains inside walkable deck bounds.
4. The marked object shows an interaction prompt and responds to the interaction input.
5. Re-entering the area does not duplicate objects or event listeners.
6. Missing optional decoration/audio does not crash the area.

## Verification notes

- The movement model provides validated deck bounds, position clamping, normalized diagonal movement, and safe handling of invalid movement inputs.
- The interaction model determines when a player is close enough to a target to see its prompt and whether an interact press should activate it. It is deliberately separate from UI and scene code.
- The standalone test runner compiled both C++ test programs with `-std=c++23 -Wall -Wextra -Wpedantic -Werror` and passed all ten scenarios.
- These are tested gameplay-logic components, not yet a player character or playable ship scene. No Geode SDK build, packaged `.geode`, device installation, or in-game playtest has been run or verified in this environment.
- The manifest now targets Geometry Dash 2.2081 on Android (the user's stated Android 64-bit target); other platform entries remain at 2.2091. The manifest declares Geode v5.0.0. The Android launcher v1.7.2 release notes state that it corresponds to Geode v5.0.0 and marks GD 2.2081 as supported. Confirm the installed Geode loader version on the device before packaging or installing.
- Verify the exact scene/input APIs for the target SDK before wiring UI and player controls.

## Next engineering steps

1. Confirm the installed Geode loader version and configure the matching Android arm64 SDK/toolchain.
2. Verify the exact scene, input, and node APIs available in that SDK.
3. Connect the tested movement model to a small ship-deck scene and visible player marker.
4. Render the marked interactable prompt and connect its activation to a real in-scene action.
5. Test scene re-entry/lifecycle behavior, then build and playtest on the target device.
