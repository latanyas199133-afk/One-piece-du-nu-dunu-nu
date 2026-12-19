# Development Progress

Last reviewed: 2026-12-19

## Current implementation

- [x] Geode CMake project and mod manifest target Android arm64, Geometry Dash 2.2081, and Geode 5.0.0.
- [x] A dedicated Grand Adventure entry opens a separate 2D Cocos2d ship-deck scene; it does not replace native Geometry Dash levels.
- [x] Ship-deck walking, bounds, proximity interaction, virtual joystick, INTERACT/BACK controls, and independent multi-touch ownership are implemented.
- [x] Helm interaction is connected to the in-memory sailing model. Interacting starts/stops sailing; while underway, the joystick controls throttle and steering, the player stays at the helm, and the HUD shows heading and speed.
- [x] Sailing model handles acceleration, speed caps, heading wrap, invalid inputs, and capped frame deltas.
- [ ] Ocean wave visuals have been added as lightweight 2D streaks that drift based on voyage distance; the latest commit still needs fresh CI verification and Android build.
- [ ] Ship movement through a navigable world, destinations, docking, island landing, and island exploration are not implemented yet.
- [ ] No 3D world or 3D rendering has been implemented. Current scene is 2D.
- [ ] Target Android install/load and real-device playtesting are not complete.

## Latest verified CI before ocean visual changes

- Android arm64 build passed on commit a590ff681d3afb991911c062ef543cc8489555e0 (workflow run 50458507280). This proves compilation/package for that commit only.
- Logic tests passed on commit a590ff681d3afb991911c062ef543cc8489555e0 (workflow run 50458507368).
- The sailing helm mapping and scene integration also passed their preceding logic and Android CI runs.
- Ocean-wave model tests and scene integration were committed afterward; the new HEAD is 7615de2df5d6fc71dff25cd720424d163afde9d2 and requires fresh CI confirmation.
- The logic runner now reports 41 scenarios across 6 test programs; this count is pending the next CI run.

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

1. Verify the latest ocean visuals with logic CI and Android arm64 build.
2. Add a deterministic, bounded voyage map with at least one test destination.
3. Make arrival/docking explicit and testable before attempting an island scene.
4. Build a compact first island with one interaction only after sailing/navigation is stable.
