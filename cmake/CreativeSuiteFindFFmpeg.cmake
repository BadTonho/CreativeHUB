# Finds FFmpeg through vcpkg's FindFFMPEG module when vcpkg provides one.
#
# vcpkg's Qt installs share/Qt6/FindFFmpeg.cmake. On a case-insensitive file
# system find_package(FFMPEG MODULE) can load that file instead of vcpkg's
# FindFFMPEG.cmake, which silently drops avfilter, swresample and swscale and
# ends in unresolved symbols at link time. Putting vcpkg's FFmpeg directory
# first for this call avoids it. Without vcpkg nothing changes.
#
# A macro, so the FFMPEG_* result variables stay visible to the caller.
macro(creative_suite_find_ffmpeg)
    set(_creative_suite_module_path "${CMAKE_MODULE_PATH}")
    if(DEFINED VCPKG_INSTALLED_DIR AND DEFINED VCPKG_TARGET_TRIPLET)
        set(_creative_suite_ffmpeg_dir
            "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/share/ffmpeg")
        if(EXISTS "${_creative_suite_ffmpeg_dir}/FindFFMPEG.cmake")
            list(INSERT CMAKE_MODULE_PATH 0 "${_creative_suite_ffmpeg_dir}")
        endif()
    endif()
    find_package(FFMPEG MODULE REQUIRED COMPONENTS ${ARGN})
    set(CMAKE_MODULE_PATH "${_creative_suite_module_path}")
endmacro()
