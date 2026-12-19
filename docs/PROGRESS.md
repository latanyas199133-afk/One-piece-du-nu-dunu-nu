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
- [x] A first village quest now has a visible sailor and supply-cache marker: talk to the sailor, accept the cache request, inspect the cache, then return to the sailor. Quest state remains in memory only.
- [x] Returning to the ship recreates the deck with the current in-memory voyage and sailing state; no persistence or native save access was added.
- [ ] Multi-touch walking/interaction behavior, touch cancellation, scene re-entry, and real-device layout still need Android gameplay verification.
- [ ] A player-visible map/route selector and docking animation are not implemented yet.
- [ ] No 3D world or 3D rendering has been implemented. Current scenes are 2D.
- [ ] Target Android install/load and real-device playtesting are not complete.

## Latest verification

- On commit e7cfa283db19e18d5b096195d7d154e910bb2706, the Android arm64 Geode build passed (workflow run 50459875487) and the C++23 logic suite plus source-pattern guard passed (workflow run 50459875496). These checks cover the docked first-island scene before the new NPC quest slice.
- The first-island NPC quest model now has 15 focused scenarios; the overall suite is updated to 67 scenarios across 8 test programs. Logic CI passed on the NPC quest scene commit (run 50460109844) and the subsequent progress-ledger commit (run 50460124207), including the source-pattern guard.
- The NPC quest's Android arm64 build is still running on commit ad46df1c4373dffc260395ebddbec42f8b88cfe0. The newer walking-touch ownership change is awaiting both CI workflows on commit a77adf1aaec0318262e9acfd527639d32d623b98.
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

1. Verify the new NPC quest slice with logic CI and an Android arm64 build.
2. Finish CI verification for independent island walking-touch ownership, then validate scene lifecycle and responsive layout on a real Android device.
3. Keep all progress in memory until the full mod-owned persistence safety audit and test plan are ready.
