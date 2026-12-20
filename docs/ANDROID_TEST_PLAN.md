# Android isolated test plan

## Status

Planning only. No Android installation or gameplay test has been performed. Do not install this build on a primary Geometry Dash setup.

## Safety boundary

- Use a spare Android device if available. Otherwise use a newly created, clearly named Geode Launcher profile dedicated to testing; never select the profile containing the player's normal Geometry Dash data.
- Do not import or copy the player's primary Geometry Dash saves, levels, account data, or settings into the test profile.
- Do not sign in to the player's primary Geometry Dash account during testing.
- Confirm the launcher's active profile and actual base directory on-device before installing anything. Launcher source indicates a profile-specific `profiles/<profile>` base path can be used, but the exact path depends on launcher build and active profile.
- Keep a separate backup of the test profile only. Do not use any operation that resets or cleans the primary profile.
- Stop immediately if the active profile or save paths cannot be distinguished confidently.

## Pre-install gates

1. The Android arm64 CI build for the exact commit under test must pass.
2. The logic-test workflow and player-data source guard for that same commit must pass.
3. Review the exact artifact name, build commit, and SHA-256; do not use an artifact from an earlier commit.
4. Confirm the test device is running the intended Geometry Dash and Geode Launcher versions.
5. Confirm the test profile is empty or contains only disposable test data.
6. Capture baseline file metadata and SHA-256 hashes for the test profile's native save files if present, especially `save/CCGameManager.dat` and `save/CCLocalLevels.dat`. Record the actual resolved base path without sharing private account data.

## Staged gameplay checks

1. Launch Geometry Dash and confirm the mod loads without crashing.
2. Open Grand Adventure and verify the ship-deck scene opens and BACK returns cleanly.
3. Walk around the deck; verify bounds, joystick response, and no movement outside the deck.
4. Interact with the helm; verify sailing HUD, steering, throttle, and destination arrival.
5. Dock at the destination and enter the first island.
6. Walk the island path, inspect the landmark sign, speak to the sailor, collect supplies, and discover the seashell.
7. Return to the ship and revisit the island; verify in-session quest/reward/discovery state remains consistent.
8. Exercise multi-touch (walking while interacting), touch cancellation, repeated scene entry/exit, and screen rotation/resizing where supported.
9. Close and relaunch the game. Current adventure quest/reward/discovery state is intentionally in-memory, so it is expected to reset after a full process restart; do not treat that as a defect until persistent adventure saves are deliberately designed.
10. Inspect logs and confirm no crashes, hangs, or unexpected file access.

## Post-test data checks

- Recompute hashes and metadata for the test profile's native Geometry Dash save files.
- Compare with the pre-install baseline. Any unexpected change is a stop condition; do not continue testing or copy data back to the primary profile.
- Inspect only the dedicated Geode mod folder `save/geode/mods/grand-adventure.one-piece` for the SDK-managed `settings.json` and `saved.json` files. Their existence is expected Geode behavior; they must not replace or overlap the native save files.
- Record device model, Android version, launcher build, game version, active profile name, artifact commit/SHA, test results, and any relevant log excerpts. Avoid collecting account identifiers or private save contents.

## Uninstall / recovery

- Do not use any “delete save data”, “reset”, or broad cleanup action during the test.
- If a failure occurs, stop, preserve the test profile, and record logs before attempting recovery.
- Never restore test files over a primary profile. Keep the test profile disposable and separate.

## Release decision

A successful CI build is not a successful device test. Do not call the mod safe or ready for general installation until the isolated runtime test, file-path verification, and native-save hash comparison have all passed.
