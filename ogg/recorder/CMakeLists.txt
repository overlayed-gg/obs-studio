cmake_minimum_required(VERSION 3.28...3.30)

# Overlayed: the recorder process, see README.md. Added by ogg/ogg.cmake.

include(FetchContent)

# Used header-only with its bundled fmt, so spdlog's own CMake project is skipped (SOURCE_SUBDIR has no CMakeLists.txt).
FetchContent_Declare(
  spdlog
  URL https://github.com/gabime/spdlog/archive/refs/tags/v1.17.0.tar.gz
  URL_HASH SHA256=d8862955c6d74e5846b3f580b1605d2428b11d97a410d86e2fb13e857cd3a744
  DOWNLOAD_EXTRACT_TIMESTAMP FALSE
  SOURCE_SUBDIR include
  SYSTEM
)
FetchContent_MakeAvailable(spdlog)

# Api: headers only
add_library(overlayed-recorder-api INTERFACE)
target_include_directories(overlayed-recorder-api INTERFACE Api/include)

# Utility: libobs wrapper and helpers
add_library(overlayed-recorder-utility STATIC)

target_sources(
  overlayed-recorder-utility
  PRIVATE
    Utility/include/Containers/ReferenceCounter.hpp
    Utility/include/Containers/ReferenceFactory.hpp
    Utility/include/Containers/Scoped.hpp
    Utility/include/Geometry/Size.hpp
    Utility/include/Helpers/Utility.hpp
    Utility/include/IPC/ChannelPipe.hpp
    Utility/include/Logging/Logger.hpp
    Utility/include/OBS/Callbacks/Calldata.hpp
    Utility/include/OBS/Callbacks/ProcHandler.hpp
    Utility/include/OBS/Callbacks/SignalHandler.hpp
    Utility/include/OBS/Core/OBS.hpp
    Utility/include/OBS/Core/OBSAudioIo.hpp
    Utility/include/OBS/Core/OBSCallbacks.hpp
    Utility/include/OBS/Core/OBSData.hpp
    Utility/include/OBS/Core/OBSVideoIo.hpp
    Utility/include/OBS/Data/Data.hpp
    Utility/include/OBS/Media/Audio.hpp
    Utility/include/OBS/Media/Video.hpp
    Utility/include/OBS/OBS.hpp
    Utility/include/OBS/Objects/Encoder.hpp
    Utility/include/OBS/Objects/EncoderAudio.hpp
    Utility/include/OBS/Objects/EncoderVideo.hpp
    Utility/include/OBS/Objects/Output.hpp
    Utility/include/OBS/Objects/Source.hpp
    Utility/include/OBS/Types/EncoderType.hpp
    Utility/include/OBS/Types/OutputType.hpp
    Utility/include/OBS/Types/SourceType.hpp
    Utility/include/OBS/Types/Type.hpp
    Utility/include/Queues/ThreadQueue.hpp
    Utility/include/Serialization/ByteReader.hpp
    Utility/include/Serialization/ByteWriter.hpp
    Utility/include/Storage/Storage.hpp
    Utility/src/Callbacks/Calldata.cpp
    Utility/src/Callbacks/ProcHandler.cpp
    Utility/src/Callbacks/SignalHandler.cpp
    Utility/src/Containers/ReferenceCounter.cpp
    Utility/src/Core/CoreOBS.cpp
    Utility/src/Core/CoreOBSCallbacks.cpp
    Utility/src/Core/CoreOBSData.cpp
    Utility/src/Data/Data.cpp
    Utility/src/IPC/ChannelPipe.cpp
    Utility/src/Logging/Logger.cpp
    Utility/src/Media/Audio.cpp
    Utility/src/Media/Video.cpp
    Utility/src/OBS.cpp
    Utility/src/Objects/Encoder.cpp
    Utility/src/Objects/EncoderAudio.cpp
    Utility/src/Objects/EncoderVideo.cpp
    Utility/src/Objects/Output.cpp
    Utility/src/Objects/Source.cpp
    Utility/src/Queues/ThreadQueue.cpp
    Utility/src/Storage/Storage.cpp
    Utility/src/Types/EncoderType.cpp
    Utility/src/Types/OutputType.cpp
    Utility/src/Types/SourceType.cpp
    Utility/src/Types/Type.cpp
)

target_include_directories(overlayed-recorder-utility PUBLIC Utility/include)
target_include_directories(overlayed-recorder-utility SYSTEM PUBLIC "${spdlog_SOURCE_DIR}/include")
target_link_libraries(overlayed-recorder-utility PUBLIC OBS::libobs)

# Recorder: the executable
add_executable(overlayed-recorder WIN32)

target_sources(
  overlayed-recorder
  PRIVATE
    Api/include/Configs/AudioConfig.hpp
    Api/include/Configs/VideoConfig.hpp
    Api/include/Encoders/Audio/AACEncoder.hpp
    Api/include/Encoders/Audio/ALACEncoder.hpp
    Api/include/Encoders/Audio/FLACEncoder.hpp
    Api/include/Encoders/Audio/OpusEncoder.hpp
    Api/include/Encoders/Audio/PCMEncoder.hpp
    Api/include/Encoders/AudioEncoder.hpp
    Api/include/Encoders/Video/AV1Encoder.hpp
    Api/include/Encoders/Video/H264Encoder.hpp
    Api/include/Encoders/Video/HEVCEncoder.hpp
    Api/include/Encoders/Video/VideoEncoderSettings.hpp
    Api/include/Encoders/VideoEncoder.hpp
    Api/include/Mixers/AudioMixed.hpp
    Api/include/Mixers/VideoMixed.hpp
    Api/include/Outputs/Output.hpp
    Api/include/Outputs/ReplayBuffer.hpp
    Api/include/Pipelines/Pipeline.hpp
    Api/include/Pipelines/PipelineReader.hpp
    Api/include/Runes/RecordRoutine.hpp
    Api/include/Sources/Audio/GameAudio.hpp
    Api/include/Sources/AudioSource.hpp
    Api/include/Sources/Video/GameVideo.hpp
    Api/include/Sources/VideoSource.hpp
    Recorder/recorder.manifest
    Recorder/src/OBS/Interface.cpp
    Recorder/src/OBS/Interface.hpp
    Recorder/src/Objects/Encoders/Audio/AudioEncoders.cpp
    Recorder/src/Objects/Encoders/Audio/AudioEncoders.hpp
    Recorder/src/Objects/Encoders/Video/AV1Encoder.cpp
    Recorder/src/Objects/Encoders/Video/H264Encoder.cpp
    Recorder/src/Objects/Encoders/Video/HEVCEncoder.cpp
    Recorder/src/Objects/Encoders/Video/VideoEncoderBackends.cpp
    Recorder/src/Objects/Encoders/Video/VideoEncoderBackends.hpp
    Recorder/src/Objects/Encoders/Video/VideoEncoders.cpp
    Recorder/src/Objects/Encoders/Video/VideoEncoders.hpp
    Recorder/src/Objects/Outputs/ReplayBuffer.cpp
    Recorder/src/Objects/Outputs/ReplayBuffer.hpp
    Recorder/src/Objects/Sources/GameCapture.cpp
    Recorder/src/Objects/Sources/GameCapture.hpp
    Recorder/src/RecordInterface.cpp
    Recorder/src/RecordInterface.hpp
    Recorder/src/RecordNotifier.cpp
    Recorder/src/RecordNotifier.hpp
    Recorder/src/main.cpp
)

target_include_directories(overlayed-recorder PRIVATE Recorder/src)
target_link_libraries(overlayed-recorder PRIVATE overlayed-recorder-api overlayed-recorder-utility)

foreach(target IN ITEMS overlayed-recorder-utility overlayed-recorder)
  target_compile_features(${target} PRIVATE cxx_std_20)
  target_compile_options(${target} PRIVATE /sdl)
  set_target_properties(
    ${target}
    PROPERTIES
      COMPILE_WARNING_AS_ERROR ON
      CXX_EXTENSIONS OFF
      FOLDER ogg
      # Static runtime, so the recorder doesn't need the VC++ redistributable
      MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"
  )
  get_target_property(target_files ${target} SOURCES)
  source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${target_files})
endforeach()

# Goes in bin/64bit: plugins are loaded from ../../core
set_target_properties_obs(overlayed-recorder PROPERTIES OUTPUT_NAME overlayed_recorder_x64)

# The OBS app (obs-studio) is removed, so the recorder takes over its job of building every module and helper
# executable and bundling their third-party DLLs (FFmpeg, x264, Qt, ...) into bin/64bit.
get_property(_ogg_executables GLOBAL PROPERTY _OBS_EXECUTABLES)
list(REMOVE_ITEM _ogg_executables overlayed-recorder)
add_dependencies(overlayed-recorder ${_ogg_executables})
_bundle_dependencies(overlayed-recorder)
