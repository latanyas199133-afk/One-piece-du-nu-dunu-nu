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
- [x] Engine-independent virtual joystick input model implemented in `src/ship/TouchInput.hpp` with deadzone, analog magnitude, and circular clamping.
- [x] Integrated ship-deck frame update implemented in `src/ship/DeckFrame.hpp`; it applies input, bounded movement, then interaction evaluation in one deterministic step.
- [x] Twenty deterministic logic scenarios are covered across four C++ test programs.
- [x] GitHub Actions workflow at `.github/workflows/ship-deck-tests.yml` runs the complete C++23 logic suite on pushes and pull requests; the latest observed run passed.
- [x] Android arm64 Geode build workflow added at `.github/workflows/android64-build.yml`.
- [x] Fixed manifest Geode version formatting from `v5.0.0` to `5.0.0` after the first Android64 configure step rejected the prefixed value. The fix is committed; a post-fix Android build result has not yet been observed.
- [ ] Geode SDK/toolchain configured and Android arm64 build verified.
- [x] First ship-deck scene prototype added in `src/ship/ShipDeckScene.cpp`, with a deck layout, player marker, helm marker, status text, and menu entry button.
- [x] Cocos2d touch callbacks and visible joystick/interact/back controls wired to the integrated deck-frame update in source.
- [x] Proximity prompt and helm-inspected response implemented in the scene source.
- [ ] Scene compiles against the exact Android Geode v5.0.0 SDK and is verified in Geometry Dash.
- [ ] Android arm64 CI build completes and uploads a `.geode` artifact.
- [ ] Replace the current one-touch control handling with verified multi-touch input so movement and INTERACT can be used together.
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
- The touch-input model converts virtual joystick coordinates to analog movement, applies a configurable deadzone, clamps diagonal input to a unit circle, and carries a separate interact-button state. It does not yet create visible touch controls or receive Android touch events.
- The deck-frame model combines touch decoding, movement/bounds clamping, and proximity interaction in the correct frame order. Five focused integration scenarios cover movement, entering interaction range during movement, boundary clamping, idle input, and out-of-range interaction.
- Earlier standalone movement and interaction test runs passed. The touch-input test was separately compiled and passed. The deck-frame test program compiled and passed locally with `-std=c++23 -Wall -Wextra -Wpedantic -Werror` (5/5 scenarios). The combined four-program runner has not yet been executed locally. GitHub Actions has completed the four-program suite successfully on multiple commits; latest observed run passed on 2026-12-19.
- The pure gameplay logic has focused test coverage, and a first Cocos2d ship-deck scene source has been added. The scene has not yet been compiled against Geode, loaded in Geometry Dash, or playtested. The first Android64 workflow failed during CMake configuration before compilation because the manifest used `"geode": "v5.0.0"`; the SDK reported version `5.0.0`. The manifest was corrected to `"geode": "5.0.0"` in commit `0e41169ab5af2a60ff64e2ae75a4e895daa2137f`. A post-fix build has not yet been observed. No installable `.geode`, device installation, or in-game runtime result has been verified.
- Static review found the scene currently uses one-by-one touch dispatch and resets both joystick and interaction state on any touch end. This means simultaneous movement plus interaction is not supported yet; proper multi-touch dispatch is a required control fix before calling the mobile scene complete.
- The manifest targets Geometry Dash 2.2081 on Android (the user's stated Android 64-bit target); other platform entries remain at 2.2091. The manifest now declares Geode 5.0.0 without a leading `v`. Confirm the installed Geode loader version on the device before packaging or installing.
- The scene prototype uses CCLayer touch callbacks, CCLayerColor panels, CCLabelBMFont labels, CCScene scene creation, and the Geode v5 `Button::createWithLabel` API. Relevant Cocos touch/layer declarations and the Geode Button declaration were inspected from the v5.0.0 source tag. This is API-source review, not a successful SDK compile.

## Next engineering steps

1. Confirm the installed Geode loader version and configure the matching Android arm64 SDK/toolchain.
2. Verify the exact scene, input, and node APIs available in that SDK.
3. Check the Android64 Geode build workflow after the manifest version-format fix and resolve any SDK/API compile errors.
4. Replace one-by-one touch handling with multi-touch handling and test joystick + INTERACT simultaneously.
5. Install on the target device and verify menu entry, movement, deck boundaries, helm prompt, interaction, back navigation, and scene re-entry.

## Player-data safety requirement

- [x] Non-negotiable safety policy documented in `docs/ARCHITECTURE.md`: Grand Adventure must never modify or delete Geometry Dash account data, created levels, settings, or native save files.
- [x] Dedicated mod-owned storage is required for all future adventure progress; destructive reset must be limited to mod-owned data and require explicit confirmation; writes must be validated, versioned, and recoverable.
- [x] Static source review of the current first ship-deck slice found no save/load or filesystem persistence calls. Its current prototype therefore has no intended save-data impact.
- [ ] Audit every future storage API and test save/load/update/corruption/reset/uninstall paths before enabling persistence. This safety requirement is not yet fully verified for the complete mod because the mod is still under development.
