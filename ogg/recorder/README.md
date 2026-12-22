# overlayed-recorder

The recorder process and its OBS wrapper, x64 only.

- `Utility/`: static lib. The `ogg::obs` wrapper over libobs (`include/OBS`) and the few helpers it and the recorder
  use: logging, a thread queue, the pipe (`IPC/ChannelPipe.hpp`), weak references and `OGG_ASSERT`. Only what the
  recorder calls is wrapped.
- `Api/`: headers only. The pipeline a recorder takes (`rec::Pipeline`), and its checks, for the
  recorder and whatever configures it.
- `Recorder/`: `overlayed_recorder_x64.exe`, controlled over a pipe.

It builds with OBS: the `windows-x64` preset includes it (through `ogg/ogg.cmake`), linked to the `libobs` of the same build.
`OGG_BUILD_RECORDER=OFF` leaves it out. To build only it and what it links:

`cmake --build --preset windows-x64 --target overlayed-recorder`

CMake downloads `spdlog`, used header-only with its bundled `fmt`. New source files have to be listed in
`CMakeLists.txt`.

[BUILDING.md](BUILDING.md) has every step to build and package it.
