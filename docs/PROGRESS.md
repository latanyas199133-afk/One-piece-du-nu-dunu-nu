# Development Progress

Last reviewed: 2026-12-19

## Current verified state

- [x] Geode CMake project and mod.json manifest exist; Android target is arm64 / Geometry Dash 2.2081 / Geode 5.0.0.
- [x] Engine-independent movement, deck bounds, proximity interaction, joystick decoding, and deterministic frame update are implemented.
- [x] The first Cocos2d ship-deck scene is implemented with a menu entry, player and helm markers, virtual joystick, INTERACT and BACK controls, prompts, and bounded movement.
- [x] A prior Android64 build completed successfully on commit 9498778af8fdfc4bab455fd33ea1e69c47a3c120 (workflow run 50457255400). This proves compilation and packaging for that commit only; it is not install/load/gameplay verification.
- [x] The prior logic suite completed successfully on commit 9498778af8fdfc4bab455fd33ea1e69c47a3c120 (workflow run 50457255355).
- [x] The latest scene implementation now uses the Geode v5.0.0 Cocos2d all-at-once touch API. Joystick and INTERACT touches are independently owned; ending one finger should release only its own control.
- [x] Touch ownership is isolated in TouchOwnership.hpp with a dedicated regression test.
- [x] Android64 build completed successfully for the all-at-once input and touch-ownership code on commit 12f8e1d65908ea0bd40eb153de449aa62b1942d6 (run 50457558970; artifact uploaded). A newer build including the safety-guard CI integration is still running.
- [x] Expanded logic suite passed (27 scenarios across 5 test programs) on commit 9f606c658d062c0e6e9ca53af882db25247b3233 (run 50457716368), including the new player-data source-pattern guard.
- [ ] Install/load on the target Android device and playtest menu entry, movement, bounds, simultaneous joystick + INTERACT, touch cancellation, back navigation, and scene re-entry.
- [x] Added an engine-independent sailing physics model with throttle, steering, acceleration, speed cap, heading wrap, and frame-delta cap. It is not yet connected to the ship scene or player controls.
- [x] Sailing model regression tests added; latest full suite passed 35 scenarios across 6 test programs on commit ed5b0b314a1746eb675ae63847ed924822955089 (run 50458183247).

## Active milestone: ship-deck prototype

Player-visible outcome: enter a ship deck, move around, stay inside deck boundaries, and inspect the helm.

Acceptance checks:
1. The area opens offline.
2. Movement responds to touch input.
3. The player remains inside walkable deck bounds.
4. The helm prompt appears in range and INTERACT activates it.
5. Joystick movement and INTERACT work at the same time using separate fingers.
6. Releasing or cancelling one finger does not release the other control.
7. Leaving and re-entering does not duplicate listeners or objects.

## Verification notes

- Movement and interaction logic is engine-independent and deterministic. Tests cover bounds, normalized diagonal movement, invalid numeric input, interaction range, joystick deadzone/magnitude, and integrated frame ordering.
- The Cocos2d all-at-once API was checked against the Geode v5.0.0 headers: CCLayer declares ccTouchesBegan/Moved/Ended/Cancelled(CCSet*, CCEvent*), kCCTouchesAllAtOnce is defined, and CCSet exposes iterators. This is API-source verification; the latest scene change still needs a fresh SDK build and in-game input test.
- Touch ownership tests cover simultaneous independent claims, rejecting duplicate claims, releasing only the matching control, ignoring unrelated/null touches, reclaiming, and clearing owners. The expanded CI run passed.
- A defense-in-depth Python source-pattern guard now runs in CI before the C++ tests. It scans runtime source for common file/persistence/network/process APIs. It passed on commit 9f606c658d062c0e6e9ca53af882db25247b3233; this is not a complete security audit and cannot prove zero risk.
- Static source review of the current tracked runtime code (src/main.cpp, src/ship/*.cpp, and src/ship/*.hpp) found no file I/O, save/load, network request, shell/process execution, or Geometry Dash account/level/settings persistence calls. The current prototype therefore has no code path intended to access or modify player saves.
- That source review is not an absolute guarantee: the mod has not been installed or run in Geometry Dash, dependency/runtime behavior has not been exhaustively audited, and no secondary-account/device test has been performed. Do not describe the feature as fully safe or ask the user to install it until the safety and runtime verification gate is met.
- No .geode package is being offered as ready for installation. A successful CI artifact is not proof of safe behavior, successful loading, or correct gameplay.

## Player-data safety requirement

Non-negotiable: never delete, overwrite, reset, migrate, or otherwise modify Geometry Dash account data, created levels, settings, or native save files.

- [x] Policy documented in docs/ARCHITECTURE.md.
- [x] Future adventure progress is required to use a dedicated mod-owned storage namespace only.
- [x] Current tracked runtime source reviewed; no persistence/file/network/process APIs or native save references were found.
- [ ] Audit all future storage API usage before persistence is introduced.
- [ ] Test save/load/upgrade/corruption/reset/uninstall behavior against mod-owned storage while verifying native Geometry Dash data remains unchanged.
- [ ] Complete target-device runtime testing. Until then, full data safety remains NOT VERIFIED.
