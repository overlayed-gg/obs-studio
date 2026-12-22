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

## Running

A full build puts the exe in `bin/obs/bin/64bit/`, next to `obs64.exe`. Start it from that folder: plugins are loaded
from `../../core`.

## Controlling it

The launcher is overlayed-native's: it creates a rune session and a `rune::RecordInterface` remote, then starts

`overlayed_recorder_x64.exe -- <pipe name> <channel> <process id>`

with the remote's channel. `ChannelPipe` is the connecting end of that session, on the pipe format of
`ChannelPipeFactory`. It gives the channel's packets to `RecordInterface::Execute`, which reads the routine
(`rec::RecordRoutine`) and its arguments (`Pipelines/PipelineReader.hpp`) and calls it. A pipeline
`rec::FindPipelineFailure` finds a problem in is refused. Saved clips are reported through `RecordNotifier`, to the
channel `ConnectNotifier` names.

The process exits once the remote is destroyed or the launcher goes: that destroys the `RecordInterface`, which holds
the queue.

Only what the recorder needs is here: it can't create sessions or channels, and routines have no results. The routine
ids and the pipeline's fields must match overlayed-native's.
