# Orca-Flashforge
Orca-Flashforge is an open source slicer for FDM printers.

- Linux 64-bit (Ubuntu 24.04 / Podman / Distrobox / Native)  
  - Detailed Step-by-Step Guide: [BUILD_README.md](BUILD_README.md)
  - Foolproof One-Command Builder: [`./build_easy.sh`](build_easy.sh)
  - Advanced Build Script: [`./build_linux.sh`](build_linux.sh)

  **Quick Start on Ubuntu 24.04 (or inside Distrobox/Podman container):**
  ```bash
  # 1. Install all system & development dependencies:
  ./build_linux.sh -u

  # 2. Run one-command build (auto-detects FlashNetwork and dependencies):
  ./build_easy.sh
  ```
  *See [BUILD_README.md](BUILD_README.md) for full instructions on setting up an isolated build container, extracting `libFlashNetwork.so`, and build flags.*

- Windows 64-bit  
  - Tools needed: Visual Studio 2022, CMake, Git, Strawberry Perl.
  - Run `build_release.bat` in `x64 Native Tools Command Prompt for VS 2022`

- Mac 64-bit  
  - Tools needed: Xcode, CMake, Git, gettext, Automake, Perl
  - run `build_release_macos.sh`

# Linux Enhancements & Bug Fixes (Flash Studio / Orca-Flashforge 1.7.15-linux.3)
This release builds on upstream `release_0817` (`1.7.15`) — the latest published FlashForge source code — and incorporates Linux stability fixes, community features, and translations. See [CHANGELOG.md](CHANGELOG.md) for the full history and version rationale.
- **Crash Prevention on Wayland, Mesa & X11**: Retains OpenGL dlopen handle in the GLAD loader, fixes `NaN` clipping discards across all 12 GLSL shaders, guards thumbnail rendering against foreign GL contexts (e.g., WebKitGTK), and guards `HintNotification`/`NotificationManager` against null `ImGui`/`ImFont` state.
- **Prepare Tab GL Canvas Restoration**: Fixed the blank 3D pane issue on Linux by restoring `enable_render(true)` and dirty flags during delayed window mapping in Wayland/GTK.
- **FlashNetwork 3.4.0 & Standalone LAN Pairing**: Accepts FlashNetwork 3.4.0 ([PR #69](https://github.com/FlashForge/Orca-Flashforge/pull/69)), logs errors via Boost.Log with cleanup on mismatch, disables default verbose auth logging, and adds `AddPrinterDialog` ([PR #131](https://github.com/FlashForge/Orca-Flashforge/pull/131)) for account-free LAN discovery and access-code pairing.
- **Default-Browser Google Sign-In & TLS Hardening**: Routes Google/OAuth redirects to the system default browser via `resources/browser-auth/` (`python3` fallback on Linux/macOS), removes WebView script injection, suppresses URL/JS logs, and enables TLS certificate verification in `Http.cpp` and `FFUtils.cpp` with host CA bundle auto-detection in AppRun.
- **First-Run Wizard, Camera & Profiles**: Creates `PRESET_SYSTEM_DIR` on first run ([PR #116](https://github.com/FlashForge/Orca-Flashforge/pull/116)), implements LAN camera stream control ([PR #39](https://github.com/FlashForge/Orca-Flashforge/pull/39)), fixes case-sensitive `.stl`/`.STL` filenames ([PR #74](https://github.com/FlashForge/Orca-Flashforge/pull/74)), and registers `orcaflashforge://` / `orcaflashforgeopen://` URL schemes ([PR #32](https://github.com/FlashForge/Orca-Flashforge/pull/32)).
- **Performance & Slicing Features**: Faster bridge merging, non-freezing 300s `MZ_BEST_SPEED` auto-backups, interactive LOD for dense meshes (>120k triangles), shared GPU/raycaster data for painted instances, and optional fuzzy-skin displacement along mesh surface normals.
- **Localizations**: Added Brazilian Portuguese (`pt_BR`) and Slovak (`sk`, [PR #81](https://github.com/FlashForge/Orca-Flashforge/pull/81)), and updated Japanese (`ja`, [PR #131](https://github.com/FlashForge/Orca-Flashforge/pull/131)).
- **Packaging in Containers**: Added container detection for Distrobox/Podman, GCC 15 GMP `-std=gnu17` compatibility, and cross-filesystem `libFlashNetwork.so` copy fallback.

## Linux development releases

GitHub Actions compiles once and packages two Ubuntu 24.04 x86_64 AppImages:
- Standard: no bundled FlashNetwork library (normal plugin lookup remains enabled).
- FlashNetwork: includes the official 1.7.9 Linux release's FlashNetwork 3.4.0 library when redistribution is authorized.

The same executable and launcher are used by both. Required CI tests must pass before publishing the pre-release. See [BUILD_README.md](BUILD_README.md) for opt-in and comparison instructions.

# License
Orca-Flashforge is licensed under the GNU Affero General Public License, version 3. Orca-Flashforge is based on Orca Slicer by SoftFever.

Orca Slicer is licensed under the GNU Affero General Public License, version 3. Orca Slicer is based on Bambu Studio by BambuLab.

Bambu Studio is licensed under the GNU Affero General Public License, version 3. Bambu Studio is based on PrusaSlicer by PrusaResearch.

PrusaSlicer is licensed under the GNU Affero General Public License, version 3. PrusaSlicer is owned by Prusa Research. PrusaSlicer is originally based on Slic3r by Alessandro Ranellucci.

Slic3r is licensed under the GNU Affero General Public License, version 3. Slic3r was created by Alessandro Ranellucci with the help of many other contributors.

The GNU Affero General Public License, version 3 ensures that if you use any part of this software in any way (even behind a web server), your software must be released under the same license.

Orca-Flashforge includes a pressure advance calibration pattern test adapted from Andrew Ellis' generator, which is licensed under GNU General Public License, version 3. Ellis' generator is itself adapted from a generator developed by Sineos for Marlin, which is licensed under GNU General Public License, version 3.

The flashforge networking plugin is based on non-free libraries from FlashForge. It is optional to the Orca-Flashforge and provides extended functionalities for FlashForge printer users.
