set(VIDEO_EDITOR_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../src")
set(VIDEO_EDITOR_TEST_BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}")
set(REFERENCE_VIDEO "${PROJECT_SOURCE_DIR}/prototypes/testdata/reference.mkv")
find_package(Threads REQUIRED)

link_libraries(
    creative-suite::composition-exchange
    creative-suite::animation
    creative-suite::composition
    creative-suite::effects
    creative-suite::diagnostics
    creative-suite::media-frame
)

add_library(creative-suite-video-editor-color-graph-test-support STATIC
    ${VIDEO_EDITOR_SOURCE_DIR}/workspaces/color/model/color_graph.cpp
    ${VIDEO_EDITOR_SOURCE_DIR}/workspaces/color/evaluation/color_graph_evaluator.cpp
    ${VIDEO_EDITOR_SOURCE_DIR}/workspaces/color/evaluation/power_window_tracker.cpp
)
target_include_directories(creative-suite-video-editor-color-graph-test-support PUBLIC
    ${VIDEO_EDITOR_SOURCE_DIR}
)
target_link_libraries(creative-suite-video-editor-color-graph-test-support PUBLIC
    creative-suite::effects
)

function(link_video_editor_color_graph_test_support target_name)
    target_link_libraries(${target_name} PRIVATE
        creative-suite-video-editor-color-graph-test-support
    )
endfunction()

macro(preserve_video_editor_test_working_directory)
    get_property(VIDEO_EDITOR_GROUP_TESTS DIRECTORY PROPERTY TESTS)
    if(VIDEO_EDITOR_GROUP_TESTS)
        set_tests_properties(${VIDEO_EDITOR_GROUP_TESTS} PROPERTIES
            WORKING_DIRECTORY "${VIDEO_EDITOR_TEST_BINARY_DIR}"
        )
    endif()
endmacro()

function(copy_ffmpeg_test_runtime target_name)
    if(WIN32)
        set(FFMPEG_TEST_RUNTIME_DLLS)
        foreach(FFMPEG_LIBRARY_DIR IN LISTS FFMPEG_LIBRARY_DIRS)
            if(FFMPEG_LIBRARY_DIR MATCHES "[/\\\\]debug([/\\\\]|$)")
                continue()
            endif()
            get_filename_component(FFMPEG_ROOT_DIR "${FFMPEG_LIBRARY_DIR}" DIRECTORY)
            foreach(FFMPEG_RUNTIME_NAME IN ITEMS avcodec avdevice avfilter avformat avutil swresample swscale)
                file(GLOB FFMPEG_RUNTIME_MATCHES
                    "${FFMPEG_ROOT_DIR}/bin/${FFMPEG_RUNTIME_NAME}-*.dll")
                list(APPEND FFMPEG_TEST_RUNTIME_DLLS ${FFMPEG_RUNTIME_MATCHES})
            endforeach()
        endforeach()
        list(REMOVE_DUPLICATES FFMPEG_TEST_RUNTIME_DLLS)

        if(FFMPEG_TEST_RUNTIME_DLLS)
            add_custom_command(TARGET ${target_name} POST_BUILD
                COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                    ${FFMPEG_TEST_RUNTIME_DLLS}
                    "$<TARGET_FILE_DIR:${target_name}>"
                VERBATIM
            )
        endif()
    endif()
endfunction()

# The official Qt installer keeps plugins in <prefix>/plugins; vcpkg keeps them in
# <prefix>/Qt6/plugins. Tests need the offscreen platform plugin from either one.
if(WIN32)
    find_package(Qt6 CONFIG REQUIRED COMPONENTS Core)
    get_target_property(_qt_core_dll Qt6::Core IMPORTED_LOCATION_RELEASE)
    if(NOT _qt_core_dll)
        get_target_property(_qt_core_dll Qt6::Core IMPORTED_LOCATION)
    endif()
    get_filename_component(_qt_bin_dir "${_qt_core_dll}" DIRECTORY)
    set(VIDEO_EDITOR_QT_PLATFORMS_DIR "${_qt_bin_dir}/../Qt6/plugins/platforms")
    if(NOT IS_DIRECTORY "${VIDEO_EDITOR_QT_PLATFORMS_DIR}")
        set(VIDEO_EDITOR_QT_PLATFORMS_DIR "${_qt_bin_dir}/../plugins/platforms")
    endif()
endif()

function(deploy_qt_test_runtime target_name)
    if(WIN32)
        get_target_property(QT_CORE_DLL Qt6::Core IMPORTED_LOCATION_RELEASE)
        if(NOT QT_CORE_DLL)
            get_target_property(QT_CORE_DLL Qt6::Core IMPORTED_LOCATION)
        endif()
        get_filename_component(QT_BIN_DIR "${QT_CORE_DLL}" DIRECTORY)
        find_program(QT_DEPLOY_TOOL windeployqt HINTS "${QT_BIN_DIR}" REQUIRED)

        add_custom_command(TARGET ${target_name} POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -P "${PROJECT_SOURCE_DIR}/cmake/run_locked_deploy.cmake" -- "${QT_DEPLOY_TOOL}"
                --no-translations
                --no-compiler-runtime
                "$<TARGET_FILE:${target_name}>"
            COMMAND "${CMAKE_COMMAND}" -E make_directory
                "$<TARGET_FILE_DIR:${target_name}>/platforms"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "${VIDEO_EDITOR_QT_PLATFORMS_DIR}/$<IF:$<CONFIG:Debug>,qoffscreend.dll,qoffscreen.dll>"
                "$<TARGET_FILE_DIR:${target_name}>/platforms"
            VERBATIM
        )
    endif()
endfunction()

add_subdirectory(application)
add_subdirectory(effects)
add_subdirectory(logging)
add_subdirectory(media)
add_subdirectory(playback)
add_subdirectory(project)
add_subdirectory(rendering)
add_subdirectory(settings)
add_subdirectory(system)
add_subdirectory(timeline)
add_subdirectory(ui)
