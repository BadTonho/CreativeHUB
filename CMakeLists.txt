cmake_minimum_required(VERSION 3.24)

project(creative_suite LANGUAGES CXX)

if(WIN32)
    enable_language(RC)
endif()

include(CTest)
include("${PROJECT_SOURCE_DIR}/cmake/AddIsolatedTest.cmake")
include("${PROJECT_SOURCE_DIR}/cmake/CreativeSuiteFindFFmpeg.cmake")

if(BUILD_TESTING)
    add_executable(creative-suite-test-check-probe cmake/test_support/test_check_probe.cpp)
    target_compile_features(creative-suite-test-check-probe PRIVATE cxx_std_20)
    target_compile_definitions(creative-suite-test-check-probe PRIVATE NDEBUG)
    add_creative_suite_test(NAME creative-suite-test-checks
        COMMAND "${CMAKE_COMMAND}"
            "-DPROBE_EXECUTABLE=$<TARGET_FILE:creative-suite-test-check-probe>"
            -P "${PROJECT_SOURCE_DIR}/cmake/test_support/verify_test_checks.cmake")
endif()

if(BUILD_TESTING)
    add_test(NAME creative-suite-find-vcpkg-ffmpeg
        COMMAND "${CMAKE_COMMAND}"
            "-DSOURCE_DIR=${PROJECT_SOURCE_DIR}"
            "-DWORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/find-ffmpeg-probe"
            -P "${PROJECT_SOURCE_DIR}/cmake/test_support/verify_find_ffmpeg.cmake")
    add_test(NAME creative-suite-locked-deploy
        COMMAND "${CMAKE_COMMAND}"
            "-DSOURCE_DIR=${PROJECT_SOURCE_DIR}"
            "-DWORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/locked-deploy-probe"
            -P "${PROJECT_SOURCE_DIR}/cmake/test_support/verify_locked_deploy.cmake")
endif()

if(BUILD_TESTING AND MSVC)
    add_executable(creative-suite-msvc-runtime-diagnostics-probe
        cmake/test_support/msvc_runtime_diagnostics_probe.cpp
        cmake/test_support/msvc_runtime_diagnostics.cpp
    )
    target_compile_features(creative-suite-msvc-runtime-diagnostics-probe PRIVATE cxx_std_20)
    add_test(NAME creative-suite-msvc-runtime-diagnostics
        CONFIGURATIONS Debug
        COMMAND "${CMAKE_COMMAND}"
            "-DPROBE_EXECUTABLE=$<TARGET_FILE:creative-suite-msvc-runtime-diagnostics-probe>"
            -P "${PROJECT_SOURCE_DIR}/cmake/test_support/verify_msvc_runtime_diagnostics.cmake")
    set_tests_properties(creative-suite-msvc-runtime-diagnostics PROPERTIES
        TIMEOUT 30
    )
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(cmake/AppVersions.cmake)

option(BUILD_VIDEO_EDITOR "Build the Video Editor application" ON)
option(BUILD_IMAGE_EDITOR "Build the standalone Image Editor application" ON)
option(BUILD_MOTION_EDITOR "Build the standalone Motion Studio application" ON)
option(BUILD_CREATIVE_HUB "Build the standalone Creative Suite Hub application" ON)

add_subdirectory(libs)

if(BUILD_VIDEO_EDITOR)
    add_subdirectory(apps/video-editor)
endif()

if(BUILD_IMAGE_EDITOR)
    add_subdirectory(apps/image-editor)
endif()

if(BUILD_MOTION_EDITOR)
    add_subdirectory(apps/motion-editor)
endif()

if(BUILD_CREATIVE_HUB)
    add_subdirectory(apps/hub)
endif()


# Research executable only; ordinary applications never enable native Vulkan export.
option(BUILD_VULKAN_NVENC_PROTOTYPE "Build the experimental Vulkan/D3D11/NVENC probe" OFF)
if(BUILD_VULKAN_NVENC_PROTOTYPE)
    add_subdirectory(prototypes/vulkan-nvenc)
endif()
