# Development Progress

Last reviewed: 2026-12-19

## Current implementation

- [x] Geode CMake project and mod manifest target Android arm64, Geometry Dash 2.2081, and Geode 5.0.0.
- [x] A dedicated Grand Adventure entry opens a separate 2D Cocos2d ship-deck scene; it does not replace native Geometry Dash levels.
- [x] Ship-deck walking, bounds, proximity interaction, virtual joystick, INTERACT/BACK controls, and independent multi-touch ownership are implemented.
- [x] Helm interaction is connected to the in-memory sailing model. Interacting starts/stops sailing; while underway, the joystick controls throttle and steering, the player stays at the helm, and the HUD shows heading and speed.
- [x] Sailing model handles acceleration, speed caps, heading wrap, invalid inputs, and capped frame deltas.
- [x] Ocean wave visuals have been added as lightweight 2D streaks that drift based on voyage distance.
- [x] A deterministic in-memory voyage map tracks ship world coordinates, clamps navigation to world bounds, calculates distance to a fixed East Blue Island destination, and detects arrival within a defined radius.
- [x] Explicit helm interaction docks the anchored ship only after it reaches the destination radius; the in-memory docked state preserves the ship's exact world position.
- [ ] A player-visible map/route selector, docking animation, island landing transition, and island exploration are not implemented yet. Docking is not the same as landing.
- [ ] No 3D world or 3D rendering has been implemented. Current scene is 2D.
- [ ] Target Android install/load and real-device playtesting are not complete.

## Latest verified CI

- Android arm64 build passed on commit 9c9a17567f102548f85b01eae497653e0fa6969b (workflow run 50459092150); the .geode artifact was uploaded. This proves compilation/package only, not device installation, runtime behavior, or data safety.
- Logic tests and the player-data source-pattern guard passed on commit 9c9a17567f102548f85b01eae497653e0fa6969b (workflow run 50459092195).
- The test runner reports 52 scenarios across 7 test programs, including 11 voyage-map scenarios for travel and docking.
- The sailing scene, ocean effects, and destination-arrival HUD compiled successfully for Android arm64. Real-device behavior remains untested.

## Player-data safety

Non-negotiable: never delete, overwrite, reset, migrate, or otherwise modify Geometry Dash account data, created levels, settings, or native save files.

- [x] Safety policy is documented in docs/ARCHITECTURE.md.
- [x] Future adventure progress is required to use a dedicated mod-owned storage namespace only.
- [x] A defense-in-depth source-pattern guard runs in CI and checks runtime source for common file, persistence, network, and process APIs.
- [x] Manual source review of tracked runtime code found no intended file I/O, save/load, network request, shell/process execution, or native Geometry Dash save access.
- [ ] Audit every future storage API before persistence is introduced.
- [ ] Test save/load/upgrade/corruption/reset/uninstall behavior using only mod-owned storage and verify native Geometry Dash data remains unchanged.
- [ ] Complete target-device runtime testing and dependency/runtime review.

The source guard and source review are not proof of absolute safety. The mod has not been installed or run on the target device, dependency/runtime behavior has not been exhaustively audited, and no secondary-account/device test has been performed. Full data safety remains NOT VERIFIED. Do not offer an installer as ready or ask the user to install it until the required safety and runtime checks are complete.

## Next vertical slice

1. Build a compact first island scene and a tested ship-to-island transition from the docked state.
2. Add one island interaction, then a return-to-ship path.
3. Keep all progress in memory until the full mod-owned persistence safety audit and test plan are ready.
