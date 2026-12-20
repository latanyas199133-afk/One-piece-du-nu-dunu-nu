# ONE PIECE: GRAND ADVENTURE

An offline-first Geometry Dash Geode adventure mod for Android (64-bit) and Geometry Dash 2.2081.

## Vision

Explore a pirate ship, sail between islands, walk around islands, meet characters, complete quests, discover treasure, and build a crew. The long-term goal is a substantial adventure experience inside Geometry Dash, developed as small, tested, playable slices.

## Current implementation

The repository has an early 2D Cocos2d prototype with:
- A walkable ship deck with bounded movement and touch controls.
- A helm that switches between anchored and underway sailing.
- Joystick steering/throttle, heading and speed HUD, and animated ocean streaks.
- A voyage model with an island destination, arrival detection, docking, and shore access.
- A first-island scene with walking, an inspectable landmark, a village sailor, a supply-cache quest, and a one-time 50-berry reward.
- A gated, one-time sea-shell discovery.
- In-memory state transfer between ship and island scenes, including quest/discovery progress when returning to the island.

This is still a 2D prototype, not a finished 3D world. Combat, bosses, Devil Fruit abilities, a full crew system, broad island/world progression, and the complete music-player feature are future work.

## Player-data safety: hard release gate

**Do not provide an installable build or tell the player to install this mod until the data-safety gate has been met.** The player's explicit requirement is that no Geometry Dash data be deleted, overwritten, reset, migrated, or modified.

Current prototype gameplay state is intended to remain in memory only. Runtime source has been checked for common file-I/O, persistence, network, and process-execution patterns, and a source-pattern guard runs in CI. That scan is defense-in-depth only: it is not a complete security audit and does not prove zero risk.

Before adding persistence or distributing an installable build:
- Audit every runtime storage/file API and all dependencies that could access player data.
- Keep any future saves in a dedicated mod-owned namespace; never modify native Geometry Dash saves, levels, settings, or account data.
- Test startup, save/load, upgrades, corruption recovery, reset, disable, and uninstall behavior.
- Preserve existing valid mod data on failed or corrupt updates; no broad deletes or automatic resets.
- Verify the packaged build and perform real-device install/load/play tests without risking the player's main data.

A successful compile or unit-test run is not proof of player-data safety.

## Tests and verification

The C++23 logic suite contains eight test programs and currently targets 89 scenarios across eight test programs. CI also runs a source-pattern player-data guard and an Android arm64 Geode build. Check [docs/PROGRESS.md](docs/PROGRESS.md) and the latest GitHub Actions runs for the exact commit-specific results. A passing logic suite does not establish that the mod works on a real Android device.

## Automation and handoff

A scheduled development automation is configured to make one bounded, testable improvement per run, update the progress ledger, and commit coherent work. It must preserve the player's work, avoid destructive data changes, and report only checks it actually ran. Check the automation's run history before assuming it has executed or made progress.

## Building

This is a Geode C++ project. Install the Geode SDK and CLI for your target Geometry Dash platform, then run `geode build` from the project root. See the official [Geode getting-started guide](https://docs.geode-sdk.org/getting-started/create-mod/) for setup.

**Important:** A source scaffold or successful CI build is not the same as a verified, safe, installable release. Real-device testing and the player-data safety gate are required.

## Music and asset rights

The mod will provide a local music-player/catalog system. It will not redistribute copyrighted One Piece soundtrack recordings, art, logos, or voice lines without permission. Players can add audio they have rights to use.
