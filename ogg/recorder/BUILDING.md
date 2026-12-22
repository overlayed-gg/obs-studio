# Building and packaging the recorder

The recorder has no build of its own: it is built as part of the OBS `windows-x64` CMake build, and the package is
the folder that build collects into, `bin/obs/`.

## 1. Prerequisites

- **Visual Studio 2026** with the **v143 toolset, version 14.44** and the **Windows SDK 10.0.26100.0**. The
  `windows-x64` preset in `CMakePresets.json` pins all three (generator `Visual Studio 18 2026`).
- **CMake 4.2 or newer**. Older versions don't know the Visual Studio 2026 generator.
- **Submodules** (obs-browser, obs-websocket, libdshowcapture):

  ```
  git submodule update --init --recursive
  ```

- **Internet access on the first configure.** CMake downloads the prebuilt obs-deps (FFmpeg, x264, curl, ...), Qt6,
  CEF (`ENABLE_BROWSER` is on) and spdlog v1.17.0 (header-only, checked against its hash).

## 2. Configure

```
cmake --preset windows-x64
```

- Creates `build_x64/`.
- Loads `ogg/ogg.cmake` through `CMAKE_PROJECT_obs-studio_INCLUDE`, which:
  - turns on `OGG_BUILD_RECORDER` (default `ON`), so `ogg/recorder` is added;
  - turns on `OGG_COLLECT_ARTIFACTS` (default `ON`);
  - forces the install prefix to `bin/obs` (`OGG_BIN_DIR` defaults to `<source>/bin`).
- Also configures a second, 32-bit build in `build_x86/`, used for the 32-bit game-capture binaries.

Pass `-DOGG_BUILD_RECORDER=OFF` to leave the recorder out.

## 3. Build

```
cmake --build --preset windows-x64
```

The build preset uses `RelWithDebInfo`; pass `--config Release` (or `Debug`) for another configuration. In order, it:

1. Builds libobs, the graphics backends (`libobs-d3d11`, `libobs-opengl`, `libobs-winrt`), `w32-pthreads` and every
   plugin.
2. Builds the 32-bit `graphics-hook32.dll`, `get-graphics-offsets32.exe` and `inject-helper32.exe`. The win-capture
   targets run `cmake --build build_x86` themselves, so nothing extra is needed.
3. Builds `overlayed-recorder-utility` (static library) and `overlayed_recorder_x64.exe` (C++20, `/sdl`, warnings as
   errors, static CRT).
   - The exe depends on every other OBS executable, so they are all built.
   - It bundles the third-party DLLs (FFmpeg, x264, Qt, ...) into `bin/64bit`, a job the removed OBS app used to do.
4. Runs `ogg-artifacts` last, which runs `cmake --install build_x64 --prefix bin/obs` and copies everything into
   `bin/obs/`. This happens for both `cmake --build` and Build Solution in Visual Studio.

To build only the recorder and what it links:

```
cmake --build --preset windows-x64 --target overlayed-recorder
```

This does not run `ogg-artifacts`, so `bin/obs/` is not updated.

## 4. Package

The package is the whole `bin/obs/` folder, with its layout kept:

```
bin/obs/
  bin/64bit/      overlayed_recorder_x64.exe, obs.dll, libobs-*.dll, w32-pthreads.dll,
                  FFmpeg / x264 / Qt / curl DLLs, obs-ffmpeg-mux.exe, obs-*-test.exe
  core/<plugin>/  plugin DLLs; core/win-capture/data holds the 32- and 64-bit hooks and helpers
  data/libobs/    effect files
```

The exe must be started from `bin/64bit`: plugins are loaded from `../../core`. Zip the folder as it is.

Notes:

- **PDBs are included** with `RelWithDebInfo`. Remove `*.pdb` for a smaller release, or keep them separately for
  crash symbols.
- **The VC++ redistributable is not needed for the recorder exe**, which uses the static CRT. The OBS DLLs next to it
  use the dynamic CRT as usual.
- **CPack still works** (`cpack -C RelWithDebInfo` in `build_x64`), but its zip is named
  `obs-studio-<version>-windows-x64.zip`. `.github/scripts/Package-Windows.ps1` wraps it and is meant for CI: it needs
  `$env:CI` set and git tags for `git describe`.
- **`bin/libobs/`**, if present, is left over from older builds. Nothing writes to it any more; don't ship it.
