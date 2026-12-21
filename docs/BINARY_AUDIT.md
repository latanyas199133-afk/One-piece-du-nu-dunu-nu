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


## Follow-up host/launcher source review (2026-12-20)

This is a source review of the public Android launcher release tag **1.9.1** (published 2026-11-25) and the Geode loader source tag **v5.0.0**. It is not a binary audit of the APK or the loader shared object installed on the player's device.

### Android launcher 1.9.1

- `LaunchUtils.getBaseDirectory` selects a base directory under the app's external-files parent for the Google Play build, or the first external media directory for the other build. If a launcher profile is active, it appends `profiles/<profile-id>/` and creates that directory. The launcher JNI exposes this base directory to Geode.
- The native Geometry Dash save directory is `<active base directory>/save/`, containing `CCGameManager.dat` and `CCLocalLevels.dat`. Geode's mod save directory is a separate sibling namespace under `<active base directory>/save/geode/mods/grand-adventure.one-piece/` according to the reviewed SDK path construction.
- The launcher source contains an optional cloud-backup workflow which opens and reads both native save files and submits their contents to the game's account-backup endpoint. This is launcher functionality, not code in Grand Adventure. The source review does not establish whether that feature is enabled or invoked on any particular user's device.
- The launcher release tag is public and identifiable, but the user's installed launcher version/build/profile is unknown. Therefore this source review cannot establish the actual active path or exact host binary on the user's device.

### Geode loader v5.0.0 source review

- Startup creates Geode-owned directories and removes a stale Geode v2 index directory when present.
- The reviewed loader reset path removes Geode's mod-runtime and temporary directories.
- Per-mod save data is created/loaded/saved beneath the mod-specific ID directory; explicit uninstall-with-delete-save-data removes that mod-specific directory.
- These reviewed cleanup paths are distinct from the native `save/CCGameManager.dat` and `save/CCLocalLevels.dat` files. This is source-level path evidence, not proof against all runtime bugs or behavior in other launcher/host versions.

### Updated conclusion

The host-source review clarifies the directory boundary and confirms that the launcher itself has a separate optional native-save cloud-backup feature. It does not show a call path from Grand Adventure to that feature. The mod's own binary review remains limited to the older exact artifact documented above; the latest commit has a fresh successful CI build, but its new artifact has not been downloaded and re-audited yet.

**Player-data safety remains NOT VERIFIED.** Still outstanding: binary inspection of the exact installed launcher/loader, confirmation of the active profile and resolved save root on a spare device, isolated install/load/gameplay, and before/after native-save hashes. Do not install on the primary profile.


## Latest commit artifact audit (2026-12-20)

The Android artifact from successful workflow run `50662573878` (commit `a4ea2b20a96cbf47e12aac5d693d62b388cc31c7`) was downloaded and inspected.

- Artifact ID: `17380298110`; artifact name: `grand-adventure-android64`.
- Downloaded outer ZIP: 1,885,501 bytes; SHA-256 `f903cf074b70a98e576050ea6268e58b5caeb50a841f1e486b473ed12ab0c187`.
- Inner Geode package: `grand-adventure.one-piece.geode`, 1,896,115 bytes; SHA-256 `b090b7f1247d7c49ea5008e6dae96b47ef2a464ebe03145c82441d332750c613`.
- Package contains the Android arm64 shared object, `mod.json`, `.geode_cache`, and `about.md` only.
- Shared object: 6,866,760 bytes; SHA-256 `fb65b7534c19455037243018db13d7a8360226bb22194d48b3c8144b677b9a5f`; ELF64 little-endian AArch64, Android API 23, NDK r29, Build ID `ebfcd13ac63784c75fc55b46f1e63047c78b6b2b`, with debug information.
- Manifest: `grand-adventure.one-piece`, version `v0.1.0`, Geode `5.0.0`, Android GD `2.2081`.
- Direct dynamic dependencies match the previously audited package: `libc.so`, `libcocos2dcpp.so`, `libfmod.so`, `libGLESv2.so`, `liblog.so`, `Geode.android64.so`, `libm.so`, `libc++_shared.so`, and `libdl.so`.
- A fresh undefined-dynamic-symbol scan again found no direct common file read/write/open/remove/rename APIs, socket/network/curl APIs, process-execution APIs, `CCFileUtils`, `CCUserDefault`, `trySaveGame`, `CCGameManager`, or `CCLocalLevels` imports. `dlopen`, `dlsym`, and `__register_atfork` are present, so indirect/runtime-resolved behavior is not ruled out.

This closes the outstanding latest-mod-artifact inspection item, but not the separately installed loader/host binary audit or on-device verification. **Player-data safety remains NOT VERIFIED.**


## Current main artifact confirmation (2026-12-20)

The Android arm64 artifact from the current main commit `8e28540a46531bd987f7f4d19c036a9d317806a2` was downloaded from successful workflow run `50662905414` and independently re-inspected.

- Artifact ID: `17380309365`, name `grand-adventure-android64`.
- Outer ZIP: 1,885,500 bytes; SHA-256 `16f231be966f1813160d254a720a9fe19d23ac51818dcc54a8ea0513386befca`.
- Inner `grand-adventure.one-piece.geode`: 1,896,115 bytes; SHA-256 `1f6908f99671112a3d337450d41dc28c21918eebed9a77bb833a4f42eaeb7e10`.
- Packaged shared object `grand-adventure.one-piece.android64.so`: 6,866,760 bytes; SHA-256 `fb65b7534c19455037243018db13d7a8360226bb22194d48b3c8144b677b9a5f`.
- The shared-object hash, ELF build ID, and direct dynamic dependency set exactly match the previously inspected `a4ea2b2` artifact. The fresh undefined-dynamic-symbol scan again found no direct common filesystem, network, process-execution, or native Geometry Dash save-helper imports. It still imports `dlopen` and `dlsym`, so runtime-resolved behavior and dependent-library behavior are outside this check.
- This current-main artifact therefore contains the same mod executable binary as the previous audit; the outer/package archive hashes differ, but the ELF bytes are identical.

This is a repeat inspection of the mod's own ELF, not an audit of the separately installed Geode loader or launcher APK. **Player-data safety remains NOT VERIFIED**, and no device installation or gameplay test has occurred.


## Route-guidance build artifact audit (2026-12-20)

The Android arm64 artifact for current main commit `a4a2b599bf247c7dba8815fe3399f08c7a783537` was downloaded from successful workflow run `50664287315` and inspected after the route-bearing HUD change.

- Artifact ID: `17381393104`, name `grand-adventure-android64`.
- Outer ZIP: 1,886,326 bytes; SHA-256 `fd7c088bb2c7a445b9172b924590f962fc654879c65df64caba2c79f5f24e474`.
- Inner `grand-adventure.one-piece.geode`: 1,896,535 bytes; SHA-256 `3fd82f2e87a808dbda01720db5ab5b8310604e677607aa19ba491019c140c8a4`.
- Shared object `grand-adventure.one-piece.android64.so`: 6,868,128 bytes; SHA-256 `f2d51df1b15ea5e8b1fb643b652c2ce0ddec5093acdb61462655595578392085`.
- ELF: 64-bit little-endian AArch64, Android API 23, NDK r29, Build ID `89cd0f86d89e622fbf08861bd71f15c60286b9a2`, with debug information.
- Manifest: mod ID `grand-adventure.one-piece`, version `v0.1.0`, Geode `5.0.0`, Android Geometry Dash `2.2081`.
- Package entries are the shared object, `mod.json`, `.geode_cache`, and `about.md`; no other executable or bundled asset files were present.
- Direct dependencies remain `libc.so`, `libcocos2dcpp.so`, `libfmod.so`, `libGLESv2.so`, `liblog.so`, `Geode.android64.so`, `libm.so`, `libc++_shared.so`, and `libdl.so`.
- The undefined dynamic-symbol scan found no direct common file read/write/open/remove/rename APIs, socket/network/curl APIs, process-execution APIs, or native Geometry Dash save-helper imports. It includes `dlopen`, `dlsym`, `__register_atfork`, and ordinary Cocos/Geode symbols. This scan cannot rule out indirect or runtime-resolved behavior.

This is a static audit of the exact Grand Adventure mod binary only. It is not an audit of the separately installed Geode loader, launcher APK, or runtime behavior. **Player-data safety remains NOT VERIFIED**; isolated device/profile verification and before/after native-save hashes are still outstanding.

## Route-guidance latest-main artifact audit (2026-12-20)

The Android arm64 artifact for commit `e447e4649214a480b249508ca30018714b87096a` was downloaded from successful workflow run `50664576498` and inspected.

- Artifact ID: `17380514915`, name `grand-adventure-android64`.
- Outer ZIP: 1,886,325 bytes; SHA-256 `62ffc3831710465a62e250d61b3ae243fde82bac1a95e95a3f25196667a4b06e`.
- Inner `grand-adventure.one-piece.geode`: 1,896,325 bytes; SHA-256 `748f1faa4e198fbba94d39ab7db69d79c660ebf48038bf2fc7f977566fcf2588`.
- Shared object `grand-adventure.one-piece.android64.so`: 6,868,128 bytes; SHA-256 `f2d51df1b15ea5e8b1fb643b652c2ce0ddec5093acdb61462655595578392085`.
- ELF: 64-bit little-endian AArch64 shared object. Direct dependencies: `libc.so`, `libcocos2dcpp.so`, `libfmod.so`, `libGLESv2.so`, `liblog.so`, `Geode.android64.so`, `libm.so`, `libc++_shared.so`, and `libdl.so`.
- Package entries are the shared object, `mod.json`, `.geode_cache`, and `about.md`; no additional executable or bundled asset files were present.
- Undefined dynamic-symbol review found no direct common file read/write/open/remove/rename APIs, socket/network/curl APIs, process-execution APIs, or native Geometry Dash save-helper imports. `dlopen` and `dlsym` are present, so runtime-resolved behavior and dependent-library behavior are not ruled out.

The Android build job completed successfully and uploaded this artifact. The matching logic workflow completed successfully: source-pattern guard passed and all 89 scenarios across 8 test programs passed (touch ownership 7, sailing 15, voyage map 21, island model 27, plus remaining suites). This is CI and static mod-binary evidence only, not device testing or a complete safety guarantee. The separately installed Geode loader/launcher audit and isolated Android runtime/save-hash verification remain outstanding. **Player-data safety remains NOT VERIFIED.**


## Fresh main artifact audit (2026-12-21)

The Android arm64 artifact from successful workflow run `50665823875` for main commit `f81e9222208adb437b309f3b26a2edaf73cb435f` was downloaded and inspected in the working container.

- Artifact: `grand-adventure-android64`, GitHub artifact ID `17382098178`, 1,887,153 bytes; GitHub-reported digest and independently calculated outer ZIP SHA-256 both equal `7bc1e20a125fea38fb3e4c0cdae160589f22f3d2a5fe8cb18ebc83c87294e564`.
- Inner package: `grand-adventure.one-piece.geode`, 1,897,794 bytes; SHA-256 `823d40b96bab73fd6f346248de7bbe9c1facae8b65efc2434ae85b96626f05db`.
- Package entries: `grand-adventure.one-piece.android64.so` (6,872,392 bytes), `mod.json`, `.geode_cache`, and `about.md`; no other executable or bundled asset files.
- Shared object SHA-256: `0b10e106194dfe1ed8a91add670c7236eba9f6a527bf4bd1be819165dde1ba60`. ELF64 little-endian AArch64 shared object, Android API 23, NDK r29, Build ID `9fd0190a7c6292ffd683a0a25861c17905f19ad9`, with debug information.
- Direct dynamic dependencies: `libc.so`, `libcocos2dcpp.so`, `libfmod.so`, `libGLESv2.so`, `liblog.so`, `Geode.android64.so`, `libm.so`, `libc++_shared.so`, and `libdl.so`.
- The undefined dynamic symbol scan found no direct imports matching common file open/read/write/remove/rename APIs, socket/network send/receive/connect APIs, process execution APIs, `CCFileUtils`, `trySaveGame`, `CCGameManager`, or `CCLocalLevels`. This particular scan does not rule out indirect or runtime-resolved behavior; the dependency on `Geode.android64.so`, plus loader behavior and dependent libraries, remains outside the mod-binary boundary.
- The archive's actual packaged manifest remains Geode `5.0.0`, Android Geometry Dash `2.2081`; this confirms the artifact's declared target, not the version installed on the player's device.

**Result:** limited static inspection of this exact latest-main mod binary completed. It is not an install or gameplay test and does not complete the loader/host audit. Player-data safety remains **NOT VERIFIED**. Do not install on a primary Geometry Dash profile.
