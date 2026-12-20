# Android arm64 package static audit

## Scope and exact artifact

This review inspected the Android arm64 CI artifact produced by workflow run `50662259159` for repository commit `dcfe553e8862383172c4343faeb757dc8308ee95`.

- Artifact name: `grand-adventure-android64`
- GitHub artifact ID: `17380653097`
- Downloaded CI ZIP size: 1,885,500 bytes
- Downloaded CI ZIP SHA-256: `1b7895a306a0bdf471986b6dc5c0af12457566d1df4615639919a63009d50c92`
- Inner Geode package: `grand-adventure.one-piece.geode`, 1,896,115 bytes
- Inner Geode package SHA-256: `fee640b6bbeda124f03c9780b637aee0bd6a134bddae302d16287adb72219e01`
- Package entries: one Android arm64 shared object, `mod.json`, `.geode_cache`, and `about.md`. No other executable or bundled asset files were present.
- Shared object: ELF64 little-endian AArch64, Android API 23, NDK r29, Build ID `ebfcd13ac63784c75fc55b46f1e63047c78b6b2b`, with debug information (not stripped).
- The packaged manifest identifies `grand-adventure.one-piece`, version `v0.1.0`, Geode `5.0.0`, Android Geometry Dash `2.2081`.

## Checks performed

Inspected the package ZIP listing, manifest, ELF header, dynamic dependencies, undefined dynamic symbols (via `nm -D -u` and demangling), and selected strings.

The mod shared object's direct ELF dependencies are:
- `libc.so`
- `libcocos2dcpp.so`
- `libfmod.so`
- `libGLESv2.so`
- `liblog.so`
- `Geode.android64.so`
- `libm.so`
- `libc++_shared.so`
- `libdl.so`

No direct undefined dynamic imports matching common file read/write/open/remove/rename APIs, socket/network APIs, curl APIs, process execution APIs, `CCFileUtils`, `CCUserDefault`, `trySaveGame`, `CCGameManager`, or `CCLocalLevels` were found in the mod shared object. The inspected undefined symbol table does include `dlopen` and `dlsym`; those are dynamic-loader functions and mean this symbol scan alone cannot prove the absence of all indirect behavior. It also includes ordinary C/C++ runtime functions.

Strings include Cocos/Geometry Dash binding names such as `CCURLObject` and `socket`, plus build/debug paths from Geode bindings and SDK dependencies. These are string/debug metadata, not proof those APIs are called by Grand Adventure. The corresponding network/file APIs were not present as direct undefined dynamic imports in the mod shared object.

## Important SDK/loader boundary

The `.geode` package contains the Grand Adventure mod shared object, **not** the Geode loader binary `Geode.android64.so`. The loader is supplied separately by the installed Geode Launcher and appears as a dynamic dependency. Therefore this package audit is a static audit of the mod binary only; it does not complete the loader binary or all host runtime dependency audit.

Pinned Geode SDK v5.0.0 source review found:
- The loader creates the mod-specific save directory and loads `settings.json` and `saved.json` from it.
- On save, the SDK writes those two files under the mod-specific directory.
- On Android, the SDK's `writeStringSafe` deliberately falls back to direct `writeString` rather than temporary-file-plus-rename, citing performance. Therefore the SDK-managed JSON writes are not atomic on Android. This is not native Geometry Dash save access, but it is a durability caveat for Geode-managed mod data. Grand Adventure currently has no custom adventure persistence and does not call the saved-value APIs.
- The SDK's explicit mod-uninstall-with-delete-save-data path removes only that mod's save directory. The loader also has cleanup operations for Geode-owned stale index, mod runtime, and temporary directories, and per-mod temporary extraction directories. Source paths reviewed place those operations under Geode directories, not the native Geometry Dash save filenames.
- The Android launcher separately contains an optional cloud-backup feature that reads native Geometry Dash save files. That is launcher functionality, not part of this mod package; this review found no call from Grand Adventure to it.

## Result and limitations

**Result: limited static mod-binary review passed; complete player-data safety remains NOT VERIFIED.**

This review found no direct dynamic imports in the packaged Grand Adventure shared object for common filesystem, network, or process APIs, and no direct imports of native Geometry Dash save helpers. This is useful evidence, not a guarantee. Static symbol/string inspection cannot rule out indirect calls through Geode/Cocos, runtime-resolved symbols, inline syscalls, behavior in dependent libraries, loader behavior, or bugs.

Not completed:
- Static/binary audit of the separately installed `Geode.android64.so` loader and host dependencies.
- On-device confirmation of active launcher profile and actual save-root path.
- Install/launch/gameplay testing on an isolated device/profile.
- Before/after hashes of native save files.
- Any claim that the user's primary Geometry Dash data is protected in every runtime scenario.

Do not install this artifact on a primary Geometry Dash profile. Follow `ANDROID_TEST_PLAN.md` only after the remaining safety gates are satisfied.
