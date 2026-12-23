# Development Progress


## Source safety review update (2026-12-23)

- [x] Re-read the current ship scene and architecture safety boundary. Gameplay state (ship position, sailing state, island quest/discovery flags) is passed between scenes in memory; no custom adventure save/load path was added.
- [x] Reviewed the runtime-source safety guard. It rejects common file, filesystem, Geode save/config, process, socket, and URL patterns in `src/`; it is a useful regression guard, not a complete audit of the Geode loader or SDK.
- [x] Confirmed the scene code's primary gameplay operations are Cocos2d scene/UI construction, touch handling, movement, sailing, and scene transitions. This source review does not establish device runtime safety.
- [ ] Player-data safety remains **NOT VERIFIED**: Geode-managed mod settings/saved files still exist as part of the loader lifecycle, and no isolated-profile install or before/after native-save hash comparison has been performed.
- [ ] No Android runtime playtest has been performed. Do not install on the primary Geometry Dash profile.

## Latest main verification checkpoint (2026-12-23)

- [x] Current main commit: `7a79065eb556af9005d7f1362264cfed1e1c52b8`.
- [x] Android arm64 Geode Build run `51087837503` completed successfully for that exact commit.
- [x] Ship Deck Logic Tests run `51087837424` completed successfully for that exact commit.
- [x] Downloaded exact Android artifact `grand-adventure-android64` (artifact `17559362951`). Outer ZIP SHA-256: `e018d34fe9bc3b75fd6a078958b0dbb175c01064b0c86459fa0f5e45778bb6dc`; inner package SHA-256: `ab02f5f7735e90f8fe8f4bdafc42332a583916956ab81590f5723108d3067eb4`.
- [x] Inspected the package manifest and ELF. It targets Geode 5.0.0 / Android Geometry Dash 2.2081 and contains an AArch64 shared object. The shared-object SHA-256 is `0b10e106194dfe1ed8a91add670c7236eba9f6a527bf4bd1be819165dde1ba60`, identical to the previously audited current-main executable from commit `f81e922`; this latest commit does not change the packaged gameplay binary.
- [ ] No new runtime, isolated-profile, loader-binary, or native-save hash test was performed. Player-data safety remains **NOT VERIFIED**. The successful build is not permission to install on the primary Geometry Dash profile.

Last reviewed: 2026-12-22

## Latest CI status

- [x] On current main commit `422711cbb00c69b1b6071bc238b7bad2b81dd5b8`, Ship Deck Logic Tests passed (run `50820976791`) and Android arm64 Geode Build passed (run `50820976881`). Both runs completed successfully on 2026-12-21.
- [x] Confirmed branch `main` HEAD is `422711cbb00c69b1b6071bc238b7bad2b81dd5b8`; the preceding commit is `f81e9222208adb437b309f3b26a2edaf73cb435f`. The latest commit is an artifact-audit/documentation commit; it does not add gameplay code.
- [ ] No local Geode SDK checkout, Android device/runtime, or isolated Geometry Dash profile is exposed to this development run. CI's declared Geode 5.0.0 / Android GD 2.2081 build target is verified by the workflow, but the player's installed game version remains unknown. Do not infer compatibility with the player's installation.
- [ ] No on-device install, launch, touch, collision, interaction, scene re-entry, or before/after native-save test was performed in this run.

- [x] On current main commit `f81e9222208adb437b309f3b26a2edaf73cb435f`, Ship Deck Logic Tests passed (run `50665823837`) and Android arm64 Geode Build passed (run `50665823875`).
- [x] Downloaded and statically inspected the exact current-main Android artifact (artifact `17382098178`); package and shared-object hashes and ELF details are recorded in [BINARY_AUDIT.md](BINARY_AUDIT.md).

- [x] On commit `dcfe553e8862383172c4343faeb757dc8308ee95`, Ship Deck Logic Tests passed (run `50662259212`) and Android arm64 Geode Build passed (run `50662259159`).
- [x] Downloaded and statically inspected the Android artifacts for commits `a4ea2b2` and current main `8e28540`; see [BINARY_AUDIT.md](BINARY_AUDIT.md) for exact artifact IDs, SHA-256 hashes, ELF details, dynamic dependencies, and limits.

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

- Latest gameplay/toolchain code commit: `ee7e98cf532bb6ab68bfa6a7122e3f538079c81d` (`Pin Geometry Dash 2.2081 bindings revision`). The Android arm64 build and C++23 logic-test workflows both completed successfully on this commit (workflow runs `50661488366` and `50661488370`). The Android artifact was uploaded as `grand-adventure-android64`, 1,885,500 bytes, SHA-256 `b14be491e425b3162c5289f88c5d53db1f9878c21fe502f64e319792ec60532d`; it is a CI artifact, not a device-tested installer.
- The preceding Android arm64 workflow passed on commit `c2c07fef364c8f9426f4a1ce523336f969812871`, compiling `ShipDeckScene.cpp`, linking `grand-adventure.one-piece.android64.so`, and packaging the `.geode` output. The newly pinned bindings revision has now also passed the Android arm64 build workflow (run `50661488366`).
- C++23 logic tests and the player-data source-pattern guard passed on commit `c2c07fef364c8f9426f4a1ce523336f969812871`; the suite reported 79 scenarios across 8 test programs. The same logic-test workflow passed again on the pinned-bindings commit (run `50661488370`).
- The source-pattern guard reported no prohibited file-I/O, persistence, network, or process patterns. It explicitly is not a complete security audit or proof of zero risk.
- On docs commit `506bf8ee425d52c09c057d6c27f83e873a450a5f`, the logic test workflow completed successfully. The Android build for that docs commit was still running at the last status check; do not count it as passed until the workflow reports success.
- These are CI build and automated logic results only. No Android device install, launch, touch interaction, scene transition, or gameplay test has been performed. Runtime compatibility and player-data safety remain NOT VERIFIED.
- The Geode build action is pinned to verified upstream commit `dce36b35e1c3d9d8af92347760b12eba3caf4004`. The action's documented `bindings-ref` input was previously empty, which meant Geode SDK CMake defaulted to cloning the moving `geode-sdk/bindings` `main` branch.
- The workflow explicitly pins `geode-sdk/bindings` to commit `6a18740ca02332f6a2424fb14b8db39060717cb0`. That commit contains the required `bindings/2.2081` source directory, matching the project's declared Geometry Dash target. The Android and logic workflows on commit `ee7e98c` both passed, confirming the pin builds successfully.
- Geode SDK v5.0.0 root CMake defaults to `GIT_TAG main` for bindings when no override is supplied. The pinned build action checks out the requested binding ref and exports `GEODE_BINDINGS_REPO_PATH`, which the SDK CMake explicitly honors.
- SDK review found that bindings CMake may download a Codegen executable from the bindings GitHub release, or build Codegen from source if that download fails. This is build-time code generation, not evidence that Codegen ships inside the mod. The SDK loader CMake compiles loader core, server, platform and Cocos2d support; Android additionally links EGL, and the loader packages a CA bundle. Optional Breakpad is conditional on `GEODE_USE_BREAKPAD`. These are loader/runtime capabilities, not dependencies directly called by this adventure's gameplay source.

## Player-data safety

Non-negotiable: never delete, overwrite, reset, migrate, or otherwise modify Geometry Dash account data, created levels, settings, or native save files.

- [x] Safety policy is documented in docs/ARCHITECTURE.md.
- [x] Future adventure progress is required to use a dedicated mod-owned storage namespace only.
- [x] A defense-in-depth source-pattern guard runs in CI and checks runtime source for common file, persistence, network, and process APIs, including Geode saved-value/container calls and game exit/restart helpers that can trigger native game saves.
- [x] Manual source review of all tracked runtime source files found no intended file I/O, save/load, network request, shell/process execution, or native Geometry Dash save access.
- [x] The project CMake file declares the Geode SDK as its build dependency and no additional third-party runtime library dependency.
- [x] The Geode SDK v5.0.0 tag resolves to commit `119f97ca89fbd9ad0d34f76e54439b3f6b72432d`; the Android build action requests the SDK version declared in `mod.json` (`sdk: given`).
- [x] The SDK v5.0.0 CMake dependency declarations were inspected. Its GeodeBindings target links fmt 12.1.0, TulipHook 3.1.7, mat-json, nontype_functional at `6d1d08c`, GeodeResult 1.4.1, asp2 at `70fa109`, and arc 1.5.3. These are SDK build/link inputs, not evidence that each contributes executable runtime code to this mod.
- [x] The build workflow now pins the Geode bindings source revision to `6a18740ca02332f6a2424fb14b8db39060717cb0`; the pin is verified against the SDK's `GEODE_BINDINGS_REPO_PATH` override and the target 2.2081 binding directory.
- [x] Confirm the pinned bindings revision builds successfully in the Android arm64 CI workflow (run `50661488366`) and the logic-test workflow (run `50661488370`).
- [x] Static-review the actual packaged Grand Adventure Android arm64 shared object for direct file, network, process, and native-save imports; see `docs/BINARY_AUDIT.md`.
- [ ] Audit the separately installed Geode loader binary and host SDK-linked runtime components at binary level; the `.geode` artifact does not contain `Geode.android64.so`.
- Important SDK behavior confirmed in pinned Geode v5.0.0 source: `Mod::Impl::setup()` sets the mod save path to `dirs::getModsSaveDir() / metadata.getID()`, creates that directory, and automatically calls `loadData()`. `Mod::Impl::saveData()` writes `settings.json` and `saved.json` there through Geode's safe-write helper. The actual manifest ID is `grand-adventure.one-piece`, so the project-specific path is `<Geode save root>/geode/mods/grand-adventure.one-piece` (not the earlier shorthand/example ID). Therefore Geode performs standard loader-managed mod-file I/O even though Grand Adventure gameplay code does not implement custom persistence; this corrects the earlier overly broad description that the prototype had no save-file operations. `Mod::uninstall(true)` can remove this mod-specific save directory, so no custom uninstall/reset flow should be added without explicit safeguards. The Android SDK also provides generic `utils::game::exit/restart` helpers that call `AppDelegate::trySaveGame(true)` when asked to save; a scan of this project's current runtime source found no calls to those helpers. These are SDK capabilities and do not demonstrate that this mod reads or writes native Geometry Dash save files.
- The runtime-source guard now also rejects Geode saved-value/container APIs and Geode game exit/restart helpers (which can call the game's `trySaveGame(true)`), in addition to file streams/filesystem, Cocos `FileUtils`, persistence, network, and process patterns. This is a defense-in-depth pattern scan, not a binary audit or proof of absolute safety.
- [x] Inspect Geode SDK v5.0.0 mod save lifecycle and directory construction: the loader assigns each mod `<Geode save root>/geode/mods/<manifest-id>`, creates the directory, loads `settings.json` and `saved.json`, and writes those files through its standard `saveData()` lifecycle. This is SDK-managed I/O, not custom adventure progress.
- [x] Trace the Android save-root resolution through both Geode SDK v5.0.0 (`119f97ca89fbd9ad0d34f76e54439b3f6b72432d`) and the public Geode Android launcher source. The SDK calls JNI `GeodeUtils.getBaseDirectory()`; the launcher returns either `context.getExternalFilesDir(null).parentFile` for its Google Play build or `context.externalMediaDirs.first()` otherwise, and may append `profiles/<currentProfile>` when a profile is active. The SDK then uses `<base>/save`; Geode mod data is `<base>/save/geode/mods/grand-adventure.one-piece`. The launcher separately references Geometry Dash native save files as `<base>/save/CCGameManager.dat` and `<base>/save/CCLocalLevels.dat`, so the mod folder is a sibling directory under the same save root, not a separate root. The SDK's hard-coded fallback when the JNI call is unavailable is `/storage/emulated/0/Android/data/com.geode.launcher/files`; normal path selection can differ by launcher build/profile. This source trace shows intended directory separation but is not device proof or a complete safety guarantee.
- [ ] Inspect the separately installed loader binary and verify the resolved base/save paths on a dedicated test device/profile; the current artifact audit covers only the mod shared object.
- [x] Correct the project-specific SDK save path using `mod.json`: `<Geode save root>/geode/mods/grand-adventure.one-piece`.
- [ ] Audit every future custom storage API before adventure persistence is introduced.
- [ ] Test save/load/upgrade/corruption/reset/uninstall behavior using only mod-owned storage and verify native Geometry Dash data remains unchanged.
- [ ] Complete target-device runtime testing using an isolated test environment.

The source guard and source review are not proof of absolute safety. The mod has not been installed or run on the target device, the exact SDK-linked runtime behavior has not been exhaustively audited, and no secondary-account/device test has been performed. Full data safety remains NOT VERIFIED. Do not offer an installer as ready or ask the player to install it until the required safety and runtime checks are complete.

## Android test preparation

- [x] Draft a non-primary, isolated Android test procedure with CI/artifact gates, profile separation, staged gameplay checks, and native-save hash comparisons.
- See [ANDROID_TEST_PLAN.md](ANDROID_TEST_PLAN.md). This is a plan only; no device test has been run.

## Next vertical slice

1. Verify the newly pinned bindings revision by completing the Android arm64 build and logic test workflows.
2. Audit the separately installed Geode loader platform binary and host SDK-linked components; the Grand Adventure `.so` has had a limited static import review, but the loader is not bundled in the `.geode` artifact.
3. Define a controlled Android test setup that does not use the player's primary Geometry Dash data.
4. Only after the safety review, verify startup, scene lifecycle, multi-touch cancellation, and responsive layout on an isolated test device/account.
5. Keep all progress in memory until the full mod-owned persistence safety audit and test plan are ready.


## 2026-12-20 follow-up verification

- [x] Latest commit `a4ea2b20a96cbf47e12aac5d693d62b388cc31c7`: Android arm64 Geode Build run `50662573878` completed successfully; all job steps, including package upload, passed.
- [x] Same commit: Ship Deck Logic Tests run `50662573891` completed successfully; source-pattern safety guard and all logic-test steps passed.
- [x] Reviewed Android launcher source at public release tag `1.9.1` and Geode loader source at `v5.0.0`; see the follow-up section in `docs/BINARY_AUDIT.md`.
- The launcher selects a profile-specific base directory when a profile is active. Native GD saves are under that base's `save/` folder; Geode mod saves are under the distinct `save/geode/mods/<mod-id>/` namespace.
- The launcher source contains an optional cloud-backup path that reads native `CCGameManager.dat` and `CCLocalLevels.dat` and submits them to the account-backup endpoint. This is launcher functionality, not a Grand Adventure call path; whether it is enabled/used on the user's device is unknown.
- The exact installed launcher version, active profile, and device-resolved save path remain unknown. The launcher review is source-level, not an audit of the user's installed APK or loader binary.
- [ ] Download and inspect the exact latest commit's Android package binary (the prior package audit was for commit `dcfe553...`, not `a4ea2...`).
- [ ] Audit the separately installed Geode loader and host dependency binaries.
- [ ] Verify active profile/path on a spare device, then perform isolated runtime checks and compare native save hashes before/after.
- Runtime install, Android gameplay, and player-data safety remain **NOT VERIFIED**. No install or gameplay tests were performed during this review.

- [x] Downloaded and inspected the exact Android arm64 artifact from latest gameplay commit `a4ea2b20a96cbf47e12aac5d693d62b388cc31c7` (run `50662573878`, artifact `17380298110`); hashes and direct-symbol findings are recorded in `docs/BINARY_AUDIT.md`.


## Current main verification (2026-12-20)

- [x] Current main commit `8e28540a46531bd987f7f4d19c036a9d317806a2`: Android arm64 Geode Build run `50662905414` completed successfully, including package upload.
- [x] Current main commit `8e28540a46531bd987f7f4d19c036a9d317806a2`: Ship Deck Logic Tests run `50662905316` completed successfully; the source-pattern player-data guard and all logic tests passed.
- [x] Downloaded and re-inspected the exact current-main Android artifact (artifact `17380309365`); its ELF SHA-256 matches the previously audited `a4ea2b2` executable exactly. See [BINARY_AUDIT.md](BINARY_AUDIT.md).
- [ ] Separately installed Geode loader and host dependency binary audit remains outstanding.
- [ ] Isolated Android device/profile path verification, runtime gameplay, and native-save hash comparison remain outstanding. No installation or gameplay test has been performed.
- Full player-data safety remains **NOT VERIFIED**.


## Voyage distance fail-closed hardening

- [x] Changed the standalone voyage distance helper to return positive infinity for non-finite coordinates instead of zero. Invalid positions can no longer look like a zero-distance/nearby result to future callers.
- [x] Added two regression scenarios covering NaN and infinite coordinates; the voyage test program now reports 13 scenarios and the full suite target is 81 scenarios across 8 programs.
- [x] Commit `21518cf8aa1fb4770dd3cab2c7fb18da20204dc4`: Ship Deck Logic Tests passed (run `50663495507`); Android arm64 Geode Build passed (run `50663495555`).
- [ ] Follow-up stale-arrival-state hardening is recorded below; its CI is pending. No local or Android runtime test is claimed here.


## Stale voyage-arrival state hardening

- [x] Invalid ship coordinates or invalid destination data now clear `destinationReached` and set distance to positive infinity, preventing a stale arrival flag from authorizing docking after the voyage data becomes invalid.
- [x] Added three regression scenarios: invalid ship coordinates clear arrival state, invalid coordinates cannot dock, and invalid destination data clears stale arrival state.
- [x] Voyage map test program now reports 16 scenarios; full suite target is 84 scenarios across 8 test programs.
- [x] The first logic-test run for commit `5a525bb2d062d3c5dfb0573f8a021c8abe3dcac4` exposed an outdated assertion that still expected zero distance for an invalid destination radius; the source guard passed, but the logic test failed at that assertion (run `50663684694`).
- [x] Updated the invalid-radius regression assertion to expect positive infinity, matching the fail-closed behavior, in commit `3c501c8a08729f211ec17c4d7c92a1ca90099210`.
- [ ] CI for the corrected test and latest source is pending. No local or Android runtime test is claimed.


## Route guidance improvement (2026-12-20)

- [x] Added a deterministic absolute bearing helper from the ship to the East Blue Island destination, using the sailing convention (0° north, 90° east, clockwise).
- [x] The ship HUD now displays both remaining distance and route bearing so the player can steer toward the island instead of relying on distance alone.
- [x] Added five route-bearing regression scenarios for north/east/south/west and invalid coordinates; the voyage test program now reports 21 scenarios and the suite target is 89 scenarios across 8 programs.
- [x] CI verification passed on commit `a4a2b599bf247c7dba8815fe3399f08c7a783537`: logic tests run `50664287297` and Android arm64 build run `50664287315` both succeeded.
- Android install, device gameplay, multi-touch verification, and player-data safety remain NOT VERIFIED; no installer is ready for primary-profile use.


## Route-guidance artifact review (2026-12-20)

- [x] Downloaded and inspected exact Android arm64 artifact `17381393104` from successful run `50664287315`; recorded ZIP/package/ELF hashes and metadata in `docs/BINARY_AUDIT.md`.
- [x] Rechecked the packaged ELF header, Android ABI, direct dependencies, and undefined dynamic symbols. No direct common filesystem/network/process/native-GD-save helper imports were found; `dlopen`/`dlsym` remain a limitation.
- [ ] Separate Geode loader/launcher binary audit and isolated Android runtime/save-hash verification remain outstanding. Player-data safety is NOT VERIFIED.

## Latest-main route-guidance build and artifact verification (2026-12-20)

- [x] Current main commit `e447e4649214a480b249508ca30018714b87096a`: Ship Deck Logic Tests run `50664576451` passed. The player-data source-pattern guard passed; the complete suite reported 89 scenarios across 8 test programs.
- [x] Same commit: Android arm64 Geode Build run `50664576498` passed, including package upload.
- [x] Downloaded and statically inspected exact artifact `17380514915`; outer ZIP SHA-256 `62ffc3831710465a62e250d61b3ae243fde82bac1a95e95a3f25196667a4b06e`, inner package SHA-256 `748f1faa4e198fbba94d39ab7db69d79c660ebf48038bf2fc7f977566fcf2588`, shared-object SHA-256 `f2d51df1b15ea5e8b1fb643b652c2ce0ddec5093acdb61462655595578392085`. Details are in [BINARY_AUDIT.md](BINARY_AUDIT.md).
- [ ] Device install/load/gameplay, active-profile path confirmation, Geode loader/launcher binary audit, and before/after native-save hash comparison remain outstanding. Full player-data safety remains **NOT VERIFIED**; do not use the primary profile.


## Arrival notification re-arming (2026-12-20)

- [x] Fixed the ship HUD/status edge case where the island-spotted notification was permanently one-shot for the lifetime of the scene. Sailing back outside the arrival radius now re-arms the notification, so a later approach is announced again.
- [ ] C++ logic tests and Android arm64 build for this change are pending; no device playtest is claimed.
- The change is limited to scene-local UI notification state. It does not change voyage coordinates, docking rules, persistence, or Geometry Dash player data.


## Island touch-to-move improvement (2026-12-20)

- [x] Changed island touch movement from continuous travel in the initial touch direction to movement toward the held touch destination. The player now stops at the destination instead of drifting indefinitely, and moving the finger updates the destination.
- [x] Added engine-independent movement logic with bounded frame steps, destination clamping, exact stop-at-target behavior, and fail-closed handling for invalid touch coordinates.
- [ ] Logic tests and Android arm64 build are pending for this change; device touch verification remains outstanding.
- The change is runtime-only and does not add disk persistence or access Geometry Dash player data.


## Latest island-discovery visibility verification (2026-12-20)

- [x] Commit `d292e99e721ebe84b09cebb0ff4e118a5240783b` makes the supply cache visible only after the village quest is accepted, and hides it after the cache is found/completed.
- [x] The seashell is visible only after the landmark sign is inspected, and hides after collection.
- [x] Ship Deck Logic Tests run `50665313014` passed. The player-data source-pattern guard passed, and all 89 scenarios across 8 test programs passed.
- [x] Android arm64 Geode Build run `50665312976` passed, including the build/package workflow.
- [ ] Android device install/load, touch/multi-touch gameplay, scene re-entry, and player-data safety verification remain outstanding. No device test was performed; do not install on the primary profile.
- The CI artifact is a successful build output, not a device-verified release. Full player-data safety remains **NOT VERIFIED**.


## Contextual island prompts (2026-12-20)

- [x] Added contextual, state-aware interaction text for the sailor, quest acceptance/return, supply cache, landmark sign, and seashell.
- [x] Added seven focused prompt scenarios to the island model tests.
- [x] Corrected test setup so prompt-state assertions do not mutate the independent island-entry spawn assertion.
- [x] Latest logic run `50665666342` passed all eight test programs. Island model reports 34 scenarios.
- [ ] Android arm64 build run `50665666311` was still in progress at last check.
- [ ] Corrected aggregate scenario count: previous baseline was 89; seven new island prompt scenarios make the current total 96. The runner's printed aggregate was stale and is being corrected. No change to test pass/fail outcomes.
- [ ] Device install/load and isolated-profile player-data safety verification remain outstanding.
