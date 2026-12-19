# Changelog

All notable changes to this Linux-focused fork of **Flash Studio / Orca-Flashforge** are documented in this file.

## 1.7.15-linux.3 — 2026-12-19 (development)

- Build the same Linux slicer once, package a standard AppImage and a FlashNetwork 3.4.0 AppImage; keep graphics settings unchanged.
- Add explicit `-n` to both build and packaging scripts to prevent silent auto-bundling. Preserve optional runtime plugin search. Do not suppress test build failures; require nonempty CTest selection.
- Verify packaging, CLI smoke tests, byte-identical executable and launcher, and publish checked assets from the tested source commit via Actions. Bundled public assets require confirmed redistribution authorization.
- Review upstream PRs: #15's MPFR URL fix is superseded by the current pinned MPFR 4.2.2 mirrors; #28 adds filament presets, deferred pending material/profile validation. #32, #39, #47, #69, #74, #81, #116, #131 are documented in prior releases; #40 is the existing source base. Dependency update PRs #27/#29/#30 are already superseded by the CI action versions.
- Rechecked community fork heads: zamora322's latest graphics/network changes and Psych0h3ad's browser pairing are covered by .2; defer the separate identity/update-channel changes and sudharsan-gandhi's wave-overhang/mixed-color integration because they alter behavior beyond the controlled Linux packaging comparison.

## Previous Versioning Rationale

This release is versioned **`1.7.15-linux.2`** (`Orca_Flashforge_VERSION "1.7.15-linux.2"`):

- **Preserves the upstream source base (`1.7.15`)**: `FlashForge/Orca-Flashforge` `release_0817` (`84b7074b25`, tag `1.7.15`) remains the latest published source code upstream. `upstream/main` is still `1.7.0` (`c45cc8216c`), and the December 16, 2026 `1.7.25-Beta` release only attached a macOS ARM64 `.pkg` tagged on that old `main` commit without publishing new source code.
- **Avoids version collisions**: Using a `-linux.2` prerelease/build suffix avoids colliding with FlashForge's closed-source `1.7.16`–`1.7.25-Beta` binaries while staying valid SemVer and matching upstream's hyphen-suffix convention (`1.7.9-beta`).
- **Maintains CMake compatibility**: `version.inc`'s `^([0-9]+)\.([0-9]+)\.([0-9]+)` regex still extracts `MAJOR=1`, `MINOR=7`, `PATCH=15`.
- **Refreshes bundled profiles on upgrade**: Changing `Orca_Flashforge_VERSION` triggers the one-time `flashforge_profile_version` refresh in `GUI_App.cpp`, ensuring existing installations pick up the `.svg` bed texture and case-sensitive model filename fixes.
- **Retains internal engine identifiers**: `SoftFever_VERSION` stays `"2.3.2"` and `SLIC3R_VERSION` stays `"01.10.01.50"`.

---

## `1.7.15-linux.2` — 2026-12-18

### Bug Fixes & Linux / Wayland / Mesa Stability
- **First-run vendor profile crash fix** ([upstream PR #116](https://github.com/FlashForge/Orca-Flashforge/pull/116), `CarlosRoque/Orca-Flashforge` `87eff38bfe`): Create `PRESET_SYSTEM_DIR` before copying `Flashforge.json` in `GUI_App::updateVenderInfo()`.
- **Mesa/Wayland 3D model clipping & WebKitGTK GL context switching** (`zamora322/Orca-Flashforge-linux` `13c7bbdd26`, `1d6c488796`):
  - Guard all 12 GLSL shaders (`resources/shaders/{110,140}/{flat_clip,gouraud,mm_gouraud}.{vs,fs}`) against `Inf`/`NaN` clipping discards (`>= 1e5` / `<= -1e5` thresholds and explicit component comparisons).
  - Clamp `GLShaderProgram::set_uniform(..., std::array<double, 4>)` component `w` to `[-1e6, 1e6]` and change default `set_z_range(-FLT_MAX, FLT_MAX)` to `(-1e5f, 1e5f)`.
  - Add `GLCanvas3D::_set_shown_canvas_current()` across thumbnail render paths (while keeping `init()` and `m_enable_render` recovery guards) and propagate focus events via `evt.Skip()`.
- **Null `ImGui` / `ImFont` crash guards** (`zamora322/Orca-Flashforge-linux` `1d6c488796`): Guard `HintNotification` and `NotificationManager` text measurement paths when `ImGui::GetCurrentContext()` or `ImGui::GetFont()` is null.
- **FlashNetwork diagnostics, cleanup & privacy** (`sudharsan-gandhi/Orca-Flashforge` `220fe6336d`, `Psych0h3ad/FlashStudio-BrowserLAN` `cf2a1cf5f4`):
  - Route `FlashNetworkIntfc` errors through `BOOST_LOG_TRIVIAL(error)` and call `uninitlize()` if a loaded library fails the version check after `FNET_OK`.
  - Default `MultiComMgr` FlashNetwork log level to `FNET_LOG_LEVEL_OFF` (debug logging remains opt-in via `FLASHNETWORK_DEBUG`).
- **Build & AppImage packaging**:
  - Force `-std=gnu17` for `GMP` 6.2.1 configure (`deps/GMP/GMP.cmake`) for GCC 15 compatibility (`blackcaty1/Orca-Flashforge_arch`).
  - Add cross-filesystem copy fallback when staging `libFlashNetwork.so` (`zamora322/Orca-Flashforge-linux` `31916f2ce3`).
  - Auto-detect host TLS CA bundle (`CURL_CA_BUNDLE` / `SSL_CERT_FILE`) in AppRun for cross-distro TLS verification.
  - Remove 4 stray `.merge_file_*` conflict artifacts from the repository root.

### Features
- **Standalone LAN printer pairing & default-browser Google OAuth** ([upstream PR #131](https://github.com/FlashForge/Orca-Flashforge/pull/131), `Psych0h3ad/FlashStudio-BrowserLAN` `cf2a1cf5f4`, adapted for Linux & dark mode):
  - Add `AddPrinterDialog` for account-free LAN discovery and access-code pairing; prefer explicitly paired LAN connections and remove hard-coded `connectMode`/`bindStatus` filters in `DeviceData.cpp`.
  - Replace custom `SideToolsPanel` hit-testing with a proper `wxBitmapButton` using dark-mode background and GTK3 `RemoveButtonBorder()`; fix `DevListBtnClickedEvent::Clone()`.
  - Add `BrowserLoginDialog` and `resources/browser-auth/` loopback OAuth helper with cross-platform `python3` fallback on Linux/macOS and dark-mode styling.
  - Keep standard email/password `ShowUserLogin()` intact while routing Google/OAuth redirects and the new `File → Sign in using default browser` menu item to `ShowBrowserGoogleLogin()`.
  - Remove Google WebView script injection, verify script message origins, cap session auto-login retries, suppress URL/JavaScript logging in `WebView.cpp`, and update the feedback log privacy disclaimer.
  - Enable TLS certificate verification (`CURLOPT_SSL_VERIFYPEER = 1L`, `CURLOPT_SSL_VERIFYHOST = 2L`) in `Http.cpp` and `FFUtils.cpp`.
- **URL scheme completion** ([upstream PR #32](https://github.com/FlashForge/Orca-Flashforge/pull/32) follow-up): Add `x-scheme-handler/orcaflashforgeopen;` to `Orca-Flashforge.desktop` (the remaining PR #32 bits were already present in `1.7.15`).
- **Slicing & UI performance optimizations** (`guguerino/Orca-Flashforge`):
  - `5ff3c4f78a`: Call `remove_collinear(acc)` before `closing_ex()` in `LayerRegion::merge_bridges()`.
  - `6ef041ce5b`: Increase default auto-backup interval from `10s` to `300s` (with one-time `backup_interval_v2` migration), use `MZ_BEST_SPEED` for backup archives, and skip `wxBusyCursor` on background backups.
  - `36af4815ba`: Build a cached reduced-LOD index buffer for meshes >120k triangles while orbiting/zooming.
  - `d3f070aefe`: Use bounds-only `GLModel` with lazy full-mesh loading for painted volumes and share `mmuseg_models` and `MeshRaycaster` instances via 64-bit content hashing.
- **Optional fuzzy-skin displacement along mesh surface normal** (`jclaggett/Orca-Flashforge` `875bfbeaee`):
  - Ported onto `1.7.15`'s `src/libslic3r/Feature/FuzzySkin/` architecture while preserving all existing fuzzy-skin parameters (`fuzzy_skin_mode`, ripples, etc.).
  - Keeps `path` (perpendicular) as the default; adds `FuzzySkinMeshQuery` (`AABBMesh`) and Catch2 v3 unit tests (`tests/fff_print/test_fuzzy_skin.cpp`).

### Localizations & CI
- **Brazilian Portuguese (`pt_BR`)** (`AdrianWhitaker/Orca-Flashforge-BR`): Added catalog (fixing 2 trailing `\n` format errors), compiled `resources/i18n/pt_BR/Orca-Flashforge.mo`, and enabled in Preferences.
- **Slovak (`sk`)** ([upstream PR #81](https://github.com/FlashForge/Orca-Flashforge/pull/81), `mirobacigal-coder/Orca-Flashforge`): Added Slovak `.mo` catalogs and enabled in Preferences with native label `Slovenčina`.
- **Japanese (`ja`)** ([upstream PR #131](https://github.com/FlashForge/Orca-Flashforge/pull/131), `Psych0h3ad/FlashStudio-BrowserLAN`): Updated `.po`/`.mo` catalogs, `hms_ja_239.json`, `resources/web/data/text.js`, and added `resources/web/homepage-ja.js` injection via `FFWebViewPanel::OnMainLoaded`.
- **CI fixes**: Resolved absolute `ROOT_DIR` and added `fuzzy_skin` to `scripts/run_unit_tests.sh`; added `checks: write` permission and `continue-on-error: true` fallback for test publishing in `.github/workflows/build_all.yml`.

### Evaluated and Intentionally Skipped
- `guguerino/Orca-Flashforge` `orca-2.4.2-merge`: Full 2.86M-line OrcaSlicer 2.4.2 mega-merge (high regression risk; cherry-picked the 4 standalone perf commits instead).
- `jordanhubbard/Orca-Flashforge` `de-cloud` / AI slicer: Diverges from the goal of keeping FlashNetwork/LAN support and Flash Studio parity.
- `zamora322/Orca-Flashforge-linux` committed `libFlashNetwork.so`: Proprietary binary must not be committed to git; extracted externally at build time.
- `AdrianWhitaker/Orca-Flashforge-BR` Windows `.exe` installer / Go scripts: Windows-specific binary tooling not needed for source/Linux builds.
- `QuallsTech/Orca-Flashforge` `arm64-build`: CI workflow targeting upstream `1.7.15` tag on ARM64 runners (unrelated to x86_64 Linux fixes).
- `Setoku/orca-flashforge-linux`: Bazzite/NVIDIA launcher `.desktop` file only (behavior already handled by AppRun's `ZINK_FORCE_OVERRIDE` logic; noted in `BUILD_README.md`).

---

## `1.7.15_linux` — 2026-10-11 (`gcerkez/Orca-Flashforge` previous release)
- Merged upstream `release_0817` (`1.7.15`).
- Folded in upstream PR #69 (FlashNetwork 3.4.0 dynamic optional symbol loading, GTK3 16px toggle border removal, AD5M `.svg` bed texture), PR #74 (case-sensitive `.stl`/`.STL` filenames), PR #47 (ADMesh buffer bounds), PR #39 (LAN camera stream control).
- Fixed Wayland/EGL/GLAD `dlopen` retention, `LinuxDisplayBackend` detection, early thumbnail rendering guards, Prepare tab blank 3D canvas (`enable_render` restoration), dark theme harmonization, container AppImage packaging, and `build_easy.sh`.
