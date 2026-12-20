# Architecture

## Offline-first rule
The core game loop must be fully usable with networking unavailable. No startup, save-loading, movement, interaction, sailing, quest, or combat path may block on a network request.

## System boundaries
- **World/scene navigation:** enter and leave ship, sea, and island areas.
- **Player movement:** input, movement state, collision, and bounds.
- **Interactions:** nearby interactable discovery and action dispatch.
- **Ship state:** docked/sailing state, location, and heading.
- **Persistence:** versioned local save data with defaults and corruption recovery.
- **Quests/progression:** objectives and rewards independent of UI.
- **Audio:** local file/catalog playback; missing optional tracks must fail gracefully.
- **Optional online services:** isolated adapters; never required by core systems.

## First vertical slice: ship deck
**Player-visible outcome:** the player can enter a ship-deck area, move around, be stopped by deck boundaries, and interact with one marked object.

**Acceptance criteria**
1. The deck can be entered without a network connection.
2. Player movement responds to supported input.
3. The player cannot leave the defined walkable deck bounds.
4. One object displays an interaction prompt and responds to the interaction input.
5. Leaving and re-entering the area does not duplicate listeners or objects.
6. Missing optional audio or decoration does not crash the scene.

**Save impact:** none for the first prototype. Add versioned persistence only after the basic loop works.

**Tests:** movement/bounds logic tests, interaction dispatch tests, then in-game runtime playtest on the target platform.

## Future sailing slice
After the deck is stable: docked-to-sailing transition, readable heading/speed, and deterministic travel between a small set of test destinations. No real-time server simulation.

## Player-data safety (non-negotiable)
The mod must never delete, overwrite, reset, migrate, or otherwise modify Geometry Dash's own account data, level data, settings, or native save files.

- **Separate storage:** Grand Adventure progress must live only in a dedicated mod-owned storage location/key namespace. Never reuse Geometry Dash's native save paths, keys, or account/profile storage.
- **No destructive operations:** no broad directory clearing, wildcard deletion, native save replacement, or automatic reset. Any future “reset adventure” action may affect only Grand Adventure's own data and must require clear user confirmation.
- **Safe writes:** use versioned mod-owned data, validate before loading, and write atomically where supported. Keep a recoverable prior copy before replacing a valid mod save; if data is corrupt or an update fails, preserve the original bytes and fall back safely rather than deleting or silently overwriting them.
- **Compatibility:** upgrades must be additive and backward-compatible where possible. Never attempt to “repair” Geometry Dash saves.
- **Uninstall behavior:** removing the mod must not touch Geometry Dash data. Explain separately what happens to mod-owned adventure progress; do not run cleanup against game-owned storage.
- **Verification gate:** before adding persistence, review every file/storage API call and test that startup, save, load, upgrade, corruption recovery, and any reset path cannot touch native Geometry Dash data. Do not call data safety verified until these checks are actually run.

**Current status:** Grand Adventure gameplay source has no custom persistence or direct save-file operations. However, Geode's standard mod lifecycle automatically creates a mod-specific directory and loads/saves its standard `settings.json` and `saved.json` files. For this project the metadata ID is `grand-adventure.one-piece`, so the SDK path is `<Geode save root>/geode/mods/grand-adventure.one-piece`. This is SDK-managed mod data, not a custom adventure save feature. The distinction matters: the prototype does perform loader-managed mod-file I/O even though its gameplay systems remain in-memory. The Geode SDK also exposes generic exit/restart helpers that call the game's `AppDelegate::trySaveGame(true)`; the current Grand Adventure runtime source does not call those helpers. These SDK capabilities are not evidence that the mod itself accesses or modifies native Geometry Dash saves. This is a source-level finding, not a device-verified safety guarantee. The pinned Geode SDK's Android implementation of `writeStringSafe` falls back to direct file writing rather than temporary-file-plus-rename, so SDK-managed `settings.json` and `saved.json` writes are not atomic on Android. Grand Adventure currently has no custom adventure persistence; any future save implementation must not assume the SDK helper provides atomic writes on Android.
