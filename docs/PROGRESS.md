# Development Progress

Last reviewed: 2026-12-20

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
- [x] The docked ship deck has a gated GO ASHORE control that opens a separate 2D East Blue Island scene; attempts before docking are rejected with a status message.
- [x] The first island scene renders a lightweight shore, path, palms, player marker, landmark sign, INTERACT control, and return-to-ship control. Holding a touch on the shore walks the player within the tested island bounds.
- [x] A first village quest has a visible sailor and supply-cache marker: talk to the sailor, accept the cache request, inspect the cache, then return to the sailor. Quest state remains in memory only.
- [x] A live quest tracker displays the next objective at each stage: meet the sailor, accept the request, find the cache, return it, and quest complete. The island prompt explains walking and marker interactions.
- [x] Completing the first village quest grants 50 berries in the in-memory island state. The reward is one-time only; repeated NPC interactions cannot duplicate it. No currency or quest progress is written to disk.
- [x] A small sea-shell discovery is unlocked after inspecting the island sign; the player must walk to it and interact nearby. Collection is one-time and remains in memory only.
- [x] Returning to the ship and re-entering the island preserves quest, berry, sign, and sea-shell progress in memory; the player respawns at the island entrance. No persistence or native save access was added.
- [x] Returning from the island creates the destination ship scene before switching scenes; if scene/layer creation fails, the current island state is left untouched and an error message is shown.
- [ ] Multi-touch walking/interaction behavior, touch cancellation, scene re-entry, and real-device layout still need Android gameplay verification.
- [ ] A player-visible map/route selector and docking animation are not implemented yet.
- [ ] No 3D world or 3D rendering has been implemented. Current scenes are 2D.
- [ ] Target Android install/load and real-device playtesting are not complete.

## Latest verification

- Latest code commit with recorded checks: `c2c07fef364c8f9426f4a1ce523336f969812871` (`Pin Geode build action to verified revision`).
- The Android arm64 workflow passed on that code commit. It compiled `ShipDeckScene.cpp`, linked `grand-adventure.one-piece.android64.so`, packaged `grand-adventure.one-piece.geode`, and uploaded `grand-adventure-android64.zip` (artifact ID `17379787441`, uploaded size 1,885,986 bytes; SHA-256 `c6441a95a3b628f87a794e88d630097eaaa432084e5d0688f8e411916845b9b1`).
- C++23 logic tests and the player-data source-pattern guard passed on the same code commit. The suite reported 79 scenarios across 8 test programs: touch ownership (7), sailing model (15), voyage map (11), and island model (27), plus the other four test programs.
- The source-pattern guard reported no prohibited file-I/O, persistence, network, or process patterns. It explicitly is not a complete security audit or proof of zero risk.
- These are CI build and automated logic results only. No Android device install, launch, touch interaction, scene transition, or gameplay test has been performed. Runtime compatibility and player-data safety remain NOT VERIFIED.
- The Geode build action is pinned to upstream commit `dce36b35e1c3d9d8af92347760b12eba3caf4004`. The CI build still invokes external GitHub Actions and tool downloads; this is build infrastructure, not evidence of runtime dependencies being bundled in the mod.

## Player-data safety

Non-negotiable: never delete, overwrite, reset, migrate, or otherwise modify Geometry Dash account data, created levels, settings, or native save files.

- [x] Safety policy is documented in docs/ARCHITECTURE.md.
- [x] Future adventure progress is required to use a dedicated mod-owned storage namespace only.
- [x] A defense-in-depth source-pattern guard runs in CI and checks runtime source for common file, persistence, network, and process APIs.
- [x] Manual source review of all tracked runtime source files found no intended file I/O, save/load, network request, shell/process execution, or native Geometry Dash save access.
- [x] The project CMake file declares the Geode SDK as its build dependency and no additional third-party runtime library dependency.
- [x] The Geode SDK v5.0.0 tag resolves to commit `119f97ca89fbd9ad0d34f76e54439b3f6b72432d`; the Android build action requests the SDK version declared in `mod.json` (`sdk: given`).
- [x] The SDK v5.0.0 CMake dependency declarations were inspected. Its GeodeBindings target links fmt 12.1.0, TulipHook 3.1.7, mat-json, nontype_functional at `6d1d08c`, GeodeResult 1.4.1, asp2 at `70fa109`, and arc 1.5.3. These are SDK build/link inputs, not evidence that each contributes executable runtime code to this mod.
- [ ] Confirm the exact Geode bindings revision used by the CI build. The SDK v5.0.0 CMake defaults to the bindings repository's moving `main` branch when `GEODE_BINDINGS_REPO_PATH` is not supplied; the build action's environment/override behavior has not been verified.
- [ ] Audit the linked SDK platform binary and all SDK-linked components for file access, persistence, networking, and process execution; the SDK source/CMake review so far is not a complete binary or transitive-runtime audit.
- [ ] Audit every future storage API before persistence is introduced.
- [ ] Test save/load/upgrade/corruption/reset/uninstall behavior using only mod-owned storage and verify native Geometry Dash data remains unchanged.
- [ ] Complete target-device runtime testing using an isolated test environment.

The source guard and source review are not proof of absolute safety. The mod has not been installed or run on the target device, the exact bindings revision and full SDK-linked runtime behavior have not been exhaustively audited, and no secondary-account/device test has been performed. Full data safety remains NOT VERIFIED. Do not offer an installer as ready or ask the player to install it until the required safety and runtime checks are complete.

## Next vertical slice

1. Identify and pin or otherwise verify the exact Geode bindings revision used by the build, then continue auditing the linked SDK/runtime components.
2. Define a controlled Android test setup that does not use the player's primary Geometry Dash data.
3. Only after the safety review, verify startup, scene lifecycle, multi-touch cancellation, and responsive layout on an isolated test device/account.
4. Keep all progress in memory until the full mod-owned persistence safety audit and test plan are ready.
