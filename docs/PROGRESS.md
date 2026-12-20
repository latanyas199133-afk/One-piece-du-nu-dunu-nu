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
- [x] The docked ship deck now has a gated GO ASHORE control that opens a separate 2D East Blue Island scene; attempts before docking are rejected with a status message.
- [x] The first island scene renders a lightweight shore, path, palms, player marker, landmark sign, INTERACT control, and return-to-ship control. Holding a touch on the shore walks the player within the tested island bounds.
- [x] A first village quest now has a visible sailor and supply-cache marker: talk to the sailor, accept the cache request, inspect the cache, then return to the sailor. Quest state remains in memory only.
- [x] A live quest tracker now displays the next objective at each stage: meet the sailor, accept the request, find the cache, return it, and quest complete. The island prompt now explains walking and marker interactions.
- [x] Completing the first village quest grants 50 berries in the in-memory island state. The reward is one-time only; repeated NPC interactions cannot duplicate it. No currency or quest progress is written to disk.\n- [x] A small sea-shell discovery is unlocked after inspecting the island sign; the player must walk to it and interact nearby. Collection is one-time and remains in memory only.
- [x] Returning to the ship and re-entering the island preserves quest, berry, sign, and sea-shell progress in memory; the player respawns at the island entrance. No persistence or native save access was added.
- [x] Returning from the island now creates the destination ship scene before switching scenes; if scene/layer creation fails, the current island state is left untouched and an error message is shown.
- [ ] Multi-touch walking/interaction behavior, touch cancellation, scene re-entry, and real-device layout still need Android gameplay verification.
- [ ] A player-visible map/route selector and docking animation are not implemented yet.
- [ ] No 3D world or 3D rendering has been implemented. Current scenes are 2D.
- [ ] Target Android install/load and real-device playtesting are not complete.

## Latest verification

- On commit e7cfa283db19e18d5b096195d7d154e910bb2706, the Android arm64 Geode build passed (workflow run 50459875487) and the C++23 logic suite plus source-pattern guard passed (workflow run 50459875496). These checks cover the docked first-island scene before the new NPC quest slice.
- The first-island model includes the 50-berry quest reward, gated sea-shell discovery, and in-memory progress restoration across ship/island scene transitions.
- Logic CI and the player-data source-pattern guard passed for the quest tracker and reward test suite on commit b83f11d1cd10be5c808bd383a22ddc7825a07f76 (run 50460625907). An earlier intermediate reward commit had an outdated expected tracker string; the test was corrected and the later full-suite run passed.
- The Android arm64 Geode build passed on commit 3081ee3bdac5f7bf5120821b2740306fbe8e1e67 (run 50460174938), which includes the NPC quest and independent island walking-touch ownership. The Android arm64 build and logic suite both passed on the latest quest tracker/reward commit c9f57bb4ac55a50d3898449117b5ddc8f5842da6 (runs 50460663621 and 50460663618). The new sea-shell discovery is newer and awaits CI.
- Latest commit 4db233edb4e1b9ab3a560bd2a2187526fc704c65 passed the Android arm64 Geode build (run 50461127238) and C++23 logic suite plus player-data source-pattern guard (run 50461127237). The suite reported 77 scenarios across 8 programs before the island re-entry regression was added.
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

1. Finish the Android arm64 build for the live quest tracker and 50-berry reward slice.
2. Validate island/ship scene lifecycle, restored in-memory quest state, multi-touch cancellation, and responsive layout on a real Android device.
3. Keep all progress in memory until the full mod-owned persistence safety audit and test plan are ready.
