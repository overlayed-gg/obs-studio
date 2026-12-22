# Overlayed: build the recorder process (ogg/recorder) and collect build artifacts into <source>/bin on every build.
#
#   bin/obs/      the runnable OBS build (bin/64bit/obs64.exe and overlayed_recorder_x64.exe, core/, data/)
#   bin/libobs/   libobs headers (include/), import libs (lib/), DLLs (bin/64bit/), CMake configs (cmake/)
#
# Loaded right after project(obs-studio) via CMAKE_PROJECT_obs-studio_INCLUDE (see CMakePresets.json),
# so the only upstream CMakeLists.txt change is the root one adding ogg/recorder. Not passed on to the build_x86 helper
# build.
#
# Works by adding an "ogg-artifacts" target to ALL that depends on every other target in ALL and runs
# `cmake --install` once they are built, so it runs for both `cmake --build` and Build Solution in VS.

set(OGG_BIN_DIR "${CMAKE_SOURCE_DIR}/bin" CACHE PATH "Where build artifacts are collected")
option(OGG_COLLECT_ARTIFACTS "Collect build artifacts into OGG_BIN_DIR on every build" ON)
option(OGG_BUILD_RECORDER "Build the recorder process (ogg/recorder)" ON)

# Also makes a manual INSTALL target build land in bin/obs.
set(CMAKE_INSTALL_PREFIX "${OGG_BIN_DIR}/obs" CACHE PATH "Install directory" FORCE)

function(_ogg_collect_targets dir out_var)
  get_property(_excluded DIRECTORY "${dir}" PROPERTY EXCLUDE_FROM_ALL)
  if(_excluded)
    set(${out_var} "" PARENT_SCOPE)
    return()
  endif()

  set(_result "")
  get_property(_targets DIRECTORY "${dir}" PROPERTY BUILDSYSTEM_TARGETS)
  foreach(_target IN LISTS _targets)
    get_target_property(_type ${_target} TYPE)
    get_target_property(_exclude ${_target} EXCLUDE_FROM_ALL)
    if(NOT _type STREQUAL "INTERFACE_LIBRARY" AND NOT _exclude)
      list(APPEND _result ${_target})
    endif()
  endforeach()

  get_property(_subdirs DIRECTORY "${dir}" PROPERTY SUBDIRECTORIES)
  foreach(_subdir IN LISTS _subdirs)
    _ogg_collect_targets("${_subdir}" _sub_result)
    list(APPEND _result ${_sub_result})
  endforeach()

  set(${out_var} "${_result}" PARENT_SCOPE)
endfunction()

function(_ogg_add_artifacts_target)
  _ogg_collect_targets("${CMAKE_SOURCE_DIR}" _targets)

  add_custom_target(
    ogg-artifacts ALL
    COMMAND "${CMAKE_COMMAND}" --install "${CMAKE_BINARY_DIR}" --config $<CONFIG> --prefix "${OGG_BIN_DIR}/obs"
    COMMAND
      "${CMAKE_COMMAND}" --install "${CMAKE_BINARY_DIR}" --config $<CONFIG> --component Development --prefix
      "${OGG_BIN_DIR}/libobs"
    COMMENT "Collecting build artifacts into ${OGG_BIN_DIR}"
    VERBATIM
  )
  add_dependencies(ogg-artifacts ${_targets})
  set_target_properties(ogg-artifacts PROPERTIES FOLDER ogg)
endfunction()

if(OGG_COLLECT_ARTIFACTS)
  # Defer twice so this runs after the whole tree is configured, including targets OBS creates in its own
  # deferred calls.
  cmake_language(
    DEFER DIRECTORY "${CMAKE_SOURCE_DIR}"
    CALL cmake_language DEFER DIRECTORY "${CMAKE_SOURCE_DIR}" CALL _ogg_add_artifacts_target
  )
endif()
