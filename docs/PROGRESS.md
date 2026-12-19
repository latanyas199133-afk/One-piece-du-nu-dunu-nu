# Development Progress

Last reviewed: 2026-12-19

## Current implementation

- [x] Geode CMake project and mod manifest target Android arm64, Geometry Dash 2.2081, and Geode 5.0.0.
- [x] A dedicated Grand Adventure entry opens a separate 2D Cocos2d ship-deck scene; it does not replace native Geometry Dash levels.
- [x] Ship-deck walking, bounds, proximity interaction, virtual joystick, INTERACT/BACK controls, and independent multi-touch ownership are implemented.
- [x] Helm interaction is connected to the in-memory sailing model. Interacting starts/stops sailing; while underway, the joystick controls throttle and steering, the player stays at the helm, and the HUD shows heading and speed.
- [x] Sailing model handles acceleration, speed caps, heading wrap, invalid inputs, and capped frame deltas.
- [x] Ocean wave visuals have been added as lightweight 2D streaks that drift based on voyage distance.
- [x] A deterministic in-memory voyage map tracks ship world coordinates, clamps navigation to world bounds, calculates distance to a fixed East Blue Island destination, and detects arrival.
- [x] Explicit helm interaction docks the anchored ship only after it reaches the destination radius; the in-memory docked state preserves the ship's exact world position.
- [x] First-island logic model supports entry only when the ship is docked and anchored, bounded walking, a nearby landmark interaction, and returning to the ship. All state remains in memory.
- [x] The docked ship deck now has a gated GO ASHORE control that opens a separate 2D East Blue Island scene; attempts before docking are rejected with a status message.
- [x] The first island scene renders a lightweight shore, path, palms, player marker, landmark sign, INTERACT control, and return-to-ship control. Holding a touch on the shore walks the player within the tested island bounds.
- [x] Returning to the ship recreates the deck with the current in-memory voyage and sailing state; no persistence or native save access was added.
- [ ] The new scene transition and touch behavior are awaiting the current Android build and CI checks; real-device behavior is not verified.
- [ ] A player-visible map/route selector and docking animation are not implemented yet.
- [ ] No 3D world or 3D rendering has been implemented. Current scenes are 2D.
- [ ] Target Android install/load and real-device playtesting are not complete.

## Latest verification

- The previous Android arm64 build and logic CI passed on commit b6105eef1b9be87d49520fdea04058e6cc2a451b (workflow run 50459374432 for Android build; 50459374409 for logic tests).
- The first-island model and scene transition are new changes. Logic CI and Android arm64 build for the current scene commit are still running; do not treat earlier build results as verification of this new code.
- The logic test suite contains 60 scenarios across 8 test programs; the latest successful run for the model-only commit passed, while the scene commit's checks are pending.
- Real-device behavior remains untested.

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

1. Connect the first-island model to a rendered island scene and gate the ship-to-island transition on the docked state.
2. Add the landmark prompt/interaction to the scene, then implement a visible return-to-ship path.
3. Keep all progress in memory until the full mod-owned persistence safety audit and test plan are ready.
