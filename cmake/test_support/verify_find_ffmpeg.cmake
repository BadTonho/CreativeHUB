# Checks that creative_suite_find_ffmpeg() loads vcpkg's module even when a
# FindFFmpeg.cmake (as installed by vcpkg's Qt) comes first on the module path.
#
# Run with: cmake -DSOURCE_DIR=<repository> -DWORK_DIR=<scratch> -P <this file>
foreach(required IN ITEMS SOURCE_DIR WORK_DIR)
    if(NOT DEFINED ${required})
        message(FATAL_ERROR "${required} is required.")
    endif()
endforeach()

file(REMOVE_RECURSE "${WORK_DIR}")
file(WRITE "${WORK_DIR}/qt/FindFFmpeg.cmake"
    "set(FFMPEG_FOUND TRUE)\nset(FFMPEG_ORIGIN qt)\n")
file(WRITE "${WORK_DIR}/installed/test-triplet/share/ffmpeg/FindFFMPEG.cmake"
    "set(FFMPEG_FOUND TRUE)\nset(FFMPEG_ORIGIN vcpkg)\n")
file(WRITE "${WORK_DIR}/project/CMakeLists.txt" [=[
cmake_minimum_required(VERSION 3.24)
project(find_ffmpeg_probe LANGUAGES NONE)
include("${SOURCE_DIR}/cmake/CreativeSuiteFindFFmpeg.cmake")
set(CMAKE_MODULE_PATH "${WORK_DIR}/qt")
creative_suite_find_ffmpeg(AVCODEC)
if(NOT FFMPEG_ORIGIN STREQUAL "vcpkg")
    message(FATAL_ERROR "Loaded the '${FFMPEG_ORIGIN}' FFmpeg module instead of vcpkg's.")
endif()
if(NOT CMAKE_MODULE_PATH STREQUAL "${WORK_DIR}/qt")
    message(FATAL_ERROR "CMAKE_MODULE_PATH was not restored.")
endif()
]=])

execute_process(
    COMMAND "${CMAKE_COMMAND}"
        -S "${WORK_DIR}/project"
        -B "${WORK_DIR}/build"
        "-DSOURCE_DIR=${SOURCE_DIR}"
        "-DWORK_DIR=${WORK_DIR}"
        "-DVCPKG_INSTALLED_DIR=${WORK_DIR}/installed"
        -DVCPKG_TARGET_TRIPLET=test-triplet
    RESULT_VARIABLE result
    OUTPUT_VARIABLE output
    ERROR_VARIABLE error)
if(NOT result EQUAL 0)
    message(FATAL_ERROR "FFmpeg module selection failed:\n${output}\n${error}")
endif()
