add_executable(creative-suite-main-editor-timeline-dock-resize-tests
    timeline_dock_resize_test.cpp)
target_link_libraries(creative-suite-main-editor-timeline-dock-resize-tests PRIVATE
    creative-suite-main-editor-core)
target_compile_features(creative-suite-main-editor-timeline-dock-resize-tests PRIVATE cxx_std_20)
if(MSVC)
    target_compile_options(creative-suite-main-editor-timeline-dock-resize-tests PRIVATE /W4 /permissive-)
else()
    target_compile_options(creative-suite-main-editor-timeline-dock-resize-tests PRIVATE -Wall -Wextra -Wpedantic)
endif()
copy_ffmpeg_test_runtime(creative-suite-main-editor-timeline-dock-resize-tests)
deploy_qt_test_runtime(creative-suite-main-editor-timeline-dock-resize-tests)
add_creative_suite_test(
    NAME creative-suite-main-editor-timeline-dock-resize
    COMMAND creative-suite-main-editor-timeline-dock-resize-tests)
set_tests_properties(creative-suite-main-editor-timeline-dock-resize PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen;CREATIVE_SUITE_DISABLE_AUDIO_OUTPUT=1;CREATIVE_SUITE_DISABLE_GPU_PREVIEW=1")

add_executable(creative-suite-main-editor-media-pool-dock-layout-tests
    media_pool_dock_layout_test.cpp)
target_link_libraries(creative-suite-main-editor-media-pool-dock-layout-tests PRIVATE
    creative-suite-main-editor-core)
target_compile_features(creative-suite-main-editor-media-pool-dock-layout-tests PRIVATE cxx_std_20)
if(MSVC)
    target_compile_options(creative-suite-main-editor-media-pool-dock-layout-tests PRIVATE /W4 /permissive-)
else()
    target_compile_options(creative-suite-main-editor-media-pool-dock-layout-tests PRIVATE -Wall -Wextra -Wpedantic)
endif()
copy_ffmpeg_test_runtime(creative-suite-main-editor-media-pool-dock-layout-tests)
deploy_qt_test_runtime(creative-suite-main-editor-media-pool-dock-layout-tests)
add_creative_suite_test(
    NAME creative-suite-main-editor-media-pool-dock-layout
    COMMAND creative-suite-main-editor-media-pool-dock-layout-tests)
set_tests_properties(creative-suite-main-editor-media-pool-dock-layout PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen;CREATIVE_SUITE_DISABLE_AUDIO_OUTPUT=1;CREATIVE_SUITE_DISABLE_GPU_PREVIEW=1")

add_executable(creative-suite-main-editor-workspace-layout-gallery-tests
    workspace_layout_gallery_test.cpp)
target_link_libraries(creative-suite-main-editor-workspace-layout-gallery-tests PRIVATE
    creative-suite-main-editor-core)
target_compile_features(creative-suite-main-editor-workspace-layout-gallery-tests PRIVATE cxx_std_20)
if(MSVC)
    target_compile_options(creative-suite-main-editor-workspace-layout-gallery-tests PRIVATE /W4 /permissive-)
else()
    target_compile_options(creative-suite-main-editor-workspace-layout-gallery-tests PRIVATE -Wall -Wextra -Wpedantic)
endif()
copy_ffmpeg_test_runtime(creative-suite-main-editor-workspace-layout-gallery-tests)
deploy_qt_test_runtime(creative-suite-main-editor-workspace-layout-gallery-tests)
add_creative_suite_test(
    NAME creative-suite-main-editor-workspace-layout-gallery
    COMMAND creative-suite-main-editor-workspace-layout-gallery-tests)
set_tests_properties(creative-suite-main-editor-workspace-layout-gallery PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen;CREATIVE_SUITE_DISABLE_AUDIO_OUTPUT=1;CREATIVE_SUITE_DISABLE_GPU_PREVIEW=1")

add_executable(creative-suite-main-editor-media-browser-list-widget-tests
    media_browser_list_widget_test.cpp
    ${VIDEO_EDITOR_SOURCE_DIR}/main_window/main_window_support.cpp
    ${VIDEO_EDITOR_SOURCE_DIR}/main_window/main_window_support.h
    ${VIDEO_EDITOR_SOURCE_DIR}/ui/media_browser/media_browser_list_widget.cpp
    ${VIDEO_EDITOR_SOURCE_DIR}/ui/media_browser/media_browser_list_widget.h
    ${VIDEO_EDITOR_SOURCE_DIR}/ui/media_browser/media_drag_mime.h
)

target_include_directories(creative-suite-main-editor-media-browser-list-widget-tests PRIVATE
    ${VIDEO_EDITOR_SOURCE_DIR}
)

target_link_libraries(creative-suite-main-editor-media-browser-list-widget-tests PRIVATE
    creative-suite::video-media
    Qt6::Widgets
)
copy_ffmpeg_test_runtime(creative-suite-main-editor-media-browser-list-widget-tests)

target_compile_features(creative-suite-main-editor-media-browser-list-widget-tests PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(creative-suite-main-editor-media-browser-list-widget-tests PRIVATE /W4 /permissive-)
else()
    target_compile_options(creative-suite-main-editor-media-browser-list-widget-tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(WIN32)
    get_target_property(QT_CORE_DLL Qt6::Core IMPORTED_LOCATION_RELEASE)
    if(NOT QT_CORE_DLL)
        get_target_property(QT_CORE_DLL Qt6::Core IMPORTED_LOCATION)
    endif()
    get_target_property(QT_GUI_DLL Qt6::Gui IMPORTED_LOCATION_RELEASE)
    if(NOT QT_GUI_DLL)
        get_target_property(QT_GUI_DLL Qt6::Gui IMPORTED_LOCATION)
    endif()
    get_target_property(QT_WIDGETS_DLL Qt6::Widgets IMPORTED_LOCATION_RELEASE)
    if(NOT QT_WIDGETS_DLL)
        get_target_property(QT_WIDGETS_DLL Qt6::Widgets IMPORTED_LOCATION)
    endif()
    get_filename_component(QT_BIN_DIR "${QT_CORE_DLL}" DIRECTORY)
    find_program(QT_DEPLOY_TOOL windeployqt HINTS "${QT_BIN_DIR}" REQUIRED)

    add_custom_command(TARGET creative-suite-main-editor-media-browser-list-widget-tests POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${QT_CORE_DLL}"
            "${QT_GUI_DLL}"
            "${QT_WIDGETS_DLL}"
            "$<TARGET_FILE_DIR:creative-suite-main-editor-media-browser-list-widget-tests>"
        COMMAND "${CMAKE_COMMAND}" -P "${PROJECT_SOURCE_DIR}/cmake/run_locked_deploy.cmake" -- "${QT_DEPLOY_TOOL}"
            --no-translations
            --no-compiler-runtime
            "$<TARGET_FILE:creative-suite-main-editor-media-browser-list-widget-tests>"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "${VIDEO_EDITOR_QT_PLATFORMS_DIR}/$<IF:$<CONFIG:Debug>,qoffscreend.dll,qoffscreen.dll>"
            "$<TARGET_FILE_DIR:creative-suite-main-editor-media-browser-list-widget-tests>/platforms"
        VERBATIM
    )
endif()

add_creative_suite_test(
    NAME creative-suite-main-editor-media-browser-list-widget
    COMMAND creative-suite-main-editor-media-browser-list-widget-tests
)
set_tests_properties(creative-suite-main-editor-media-browser-list-widget PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)

add_executable(creative-suite-main-editor-media-browser-bin-tree-tests
    media_browser_bin_tree_widget_test.cpp
    ${VIDEO_EDITOR_SOURCE_DIR}/ui/media_browser/media_browser_bin_tree_widget.cpp
    ${VIDEO_EDITOR_SOURCE_DIR}/ui/media_browser/media_browser_bin_tree_widget.h
    ${VIDEO_EDITOR_SOURCE_DIR}/ui/media_browser/media_drag_mime.h
)

target_include_directories(creative-suite-main-editor-media-browser-bin-tree-tests PRIVATE
    ${VIDEO_EDITOR_SOURCE_DIR}
)

target_link_libraries(creative-suite-main-editor-media-browser-bin-tree-tests PRIVATE
    Qt6::Widgets
)

target_compile_features(creative-suite-main-editor-media-browser-bin-tree-tests PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(creative-suite-main-editor-media-browser-bin-tree-tests PRIVATE /W4 /permissive-)
else()
    target_compile_options(creative-suite-main-editor-media-browser-bin-tree-tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(WIN32)
    get_target_property(QT_CORE_DLL Qt6::Core IMPORTED_LOCATION_RELEASE)
    if(NOT QT_CORE_DLL)
        get_target_property(QT_CORE_DLL Qt6::Core IMPORTED_LOCATION)
    endif()
    get_target_property(QT_GUI_DLL Qt6::Gui IMPORTED_LOCATION_RELEASE)
    if(NOT QT_GUI_DLL)
        get_target_property(QT_GUI_DLL Qt6::Gui IMPORTED_LOCATION)
    endif()
    get_target_property(QT_WIDGETS_DLL Qt6::Widgets IMPORTED_LOCATION_RELEASE)
    if(NOT QT_WIDGETS_DLL)
        get_target_property(QT_WIDGETS_DLL Qt6::Widgets IMPORTED_LOCATION)
    endif()
    get_filename_component(QT_BIN_DIR "${QT_CORE_DLL}" DIRECTORY)
    find_program(QT_DEPLOY_TOOL windeployqt HINTS "${QT_BIN_DIR}" REQUIRED)

    add_custom_command(TARGET creative-suite-main-editor-media-browser-bin-tree-tests POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${QT_CORE_DLL}"
            "${QT_GUI_DLL}"
            "${QT_WIDGETS_DLL}"
            "$<TARGET_FILE_DIR:creative-suite-main-editor-media-browser-bin-tree-tests>"
        COMMAND "${CMAKE_COMMAND}" -P "${PROJECT_SOURCE_DIR}/cmake/run_locked_deploy.cmake" -- "${QT_DEPLOY_TOOL}"
            --no-translations
            --no-compiler-runtime
            "$<TARGET_FILE:creative-suite-main-editor-media-browser-bin-tree-tests>"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "${VIDEO_EDITOR_QT_PLATFORMS_DIR}/$<IF:$<CONFIG:Debug>,qoffscreend.dll,qoffscreen.dll>"
            "$<TARGET_FILE_DIR:creative-suite-main-editor-media-browser-bin-tree-tests>/platforms"
        VERBATIM
    )
endif()

add_creative_suite_test(
    NAME creative-suite-main-editor-media-browser-bin-tree
    COMMAND creative-suite-main-editor-media-browser-bin-tree-tests
)
set_tests_properties(creative-suite-main-editor-media-browser-bin-tree PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)

add_executable(creative-suite-main-editor-preview-tests
    preview_widget_test.cpp
    ${VIDEO_EDITOR_SOURCE_DIR}/ui/preview/preview_widget.cpp
    ${VIDEO_EDITOR_SOURCE_DIR}/ui/preview/preview_widget.h
    ${VIDEO_EDITOR_SOURCE_DIR}/rendering/vulkan_preview_surface.cpp
    ${VIDEO_EDITOR_SOURCE_DIR}/rendering/vulkan_preview_surface.h
    ${VIDEO_EDITOR_SOURCE_DIR}/rendering/opengl_preview_surface.cpp
    ${VIDEO_EDITOR_SOURCE_DIR}/rendering/opengl_preview_surface.h
    ${VIDEO_EDITOR_SOURCE_DIR}/rendering/preview_performance_metrics.cpp
    ${VIDEO_EDITOR_SOURCE_DIR}/rendering/preview_performance_metrics.h
    ${VIDEO_EDITOR_SOURCE_DIR}/media/video_frame.h
)

target_include_directories(creative-suite-main-editor-preview-tests PRIVATE
    ${VIDEO_EDITOR_SOURCE_DIR}
)

target_link_libraries(creative-suite-main-editor-preview-tests PRIVATE
    creative-suite::composition-opengl
    Qt6::Widgets
    Qt6::OpenGL
    Qt6::OpenGLWidgets
)

target_compile_features(creative-suite-main-editor-preview-tests PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(creative-suite-main-editor-preview-tests PRIVATE /W4 /permissive-)
else()
    target_compile_options(creative-suite-main-editor-preview-tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(WIN32)
    get_target_property(QT_CORE_DLL Qt6::Core IMPORTED_LOCATION_RELEASE)
    if(NOT QT_CORE_DLL)
        get_target_property(QT_CORE_DLL Qt6::Core IMPORTED_LOCATION)
    endif()
    get_target_property(QT_WIDGETS_DLL Qt6::Widgets IMPORTED_LOCATION_RELEASE)
    if(NOT QT_WIDGETS_DLL)
        get_target_property(QT_WIDGETS_DLL Qt6::Widgets IMPORTED_LOCATION)
    endif()
    get_target_property(QT_OPENGL_DLL Qt6::OpenGL IMPORTED_LOCATION_RELEASE)
    if(NOT QT_OPENGL_DLL)
        get_target_property(QT_OPENGL_DLL Qt6::OpenGL IMPORTED_LOCATION)
    endif()
    get_target_property(QT_OPENGL_WIDGETS_DLL Qt6::OpenGLWidgets IMPORTED_LOCATION_RELEASE)
    if(NOT QT_OPENGL_WIDGETS_DLL)
        get_target_property(QT_OPENGL_WIDGETS_DLL Qt6::OpenGLWidgets IMPORTED_LOCATION)
    endif()

    get_filename_component(QT_BIN_DIR "${QT_CORE_DLL}" DIRECTORY)
    find_program(QT_DEPLOY_TOOL windeployqt HINTS "${QT_BIN_DIR}" REQUIRED)

    add_custom_command(TARGET creative-suite-main-editor-preview-tests POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${QT_CORE_DLL}"
            "${QT_WIDGETS_DLL}"
            "${QT_OPENGL_DLL}"
            "${QT_OPENGL_WIDGETS_DLL}"
            "$<TARGET_FILE_DIR:creative-suite-main-editor-preview-tests>"
        COMMAND "${CMAKE_COMMAND}" -P "${PROJECT_SOURCE_DIR}/cmake/run_locked_deploy.cmake" -- "${QT_DEPLOY_TOOL}"
            --no-translations
            --no-compiler-runtime
            "$<TARGET_FILE:creative-suite-main-editor-preview-tests>"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "${VIDEO_EDITOR_QT_PLATFORMS_DIR}/$<IF:$<CONFIG:Debug>,qoffscreend.dll,qoffscreen.dll>"
            "$<TARGET_FILE_DIR:creative-suite-main-editor-preview-tests>/platforms"
        VERBATIM
    )
endif()

add_creative_suite_test(
    NAME creative-suite-main-editor-preview
    COMMAND creative-suite-main-editor-preview-tests
)
set_tests_properties(creative-suite-main-editor-preview PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen;CREATIVE_SUITE_DISABLE_GPU_PREVIEW=1"
)

add_executable(creative-suite-main-editor-opengl-preview-tests
    opengl_preview_test.cpp
    ${VIDEO_EDITOR_SOURCE_DIR}/ui/preview/preview_widget.cpp
    ${VIDEO_EDITOR_SOURCE_DIR}/ui/preview/preview_widget.h
    ${VIDEO_EDITOR_SOURCE_DIR}/rendering/vulkan_preview_surface.cpp
    ${VIDEO_EDITOR_SOURCE_DIR}/rendering/vulkan_preview_surface.h
    ${VIDEO_EDITOR_SOURCE_DIR}/rendering/opengl_preview_surface.cpp
    ${VIDEO_EDITOR_SOURCE_DIR}/rendering/opengl_preview_surface.h
    ${VIDEO_EDITOR_SOURCE_DIR}/rendering/preview_performance_metrics.cpp
    ${VIDEO_EDITOR_SOURCE_DIR}/rendering/preview_performance_metrics.h
    ${VIDEO_EDITOR_SOURCE_DIR}/media/video_frame.h
)
target_include_directories(creative-suite-main-editor-opengl-preview-tests PRIVATE
    ${VIDEO_EDITOR_SOURCE_DIR}
)
target_link_libraries(creative-suite-main-editor-opengl-preview-tests PRIVATE
    creative-suite::composition-opengl
    Qt6::Widgets
    Qt6::OpenGL
    Qt6::OpenGLWidgets
)
target_compile_features(creative-suite-main-editor-opengl-preview-tests PRIVATE cxx_std_20)
if(MSVC)
    target_compile_options(creative-suite-main-editor-opengl-preview-tests PRIVATE /W4 /permissive-)
else()
    target_compile_options(creative-suite-main-editor-opengl-preview-tests PRIVATE -Wall -Wextra -Wpedantic)
endif()
deploy_qt_test_runtime(creative-suite-main-editor-opengl-preview-tests)
add_creative_suite_test(
    NAME creative-suite-main-editor-opengl-preview
    SKIP_RETURN_CODE 77
    COMMAND creative-suite-main-editor-opengl-preview-tests
)
if(WIN32)
    set_tests_properties(creative-suite-main-editor-opengl-preview PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=windows"
    )
elseif(APPLE)
    set_tests_properties(creative-suite-main-editor-opengl-preview PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=cocoa"
    )
else()
    set_tests_properties(creative-suite-main-editor-opengl-preview PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
    )
endif()

add_executable(creative-suite-main-editor-workspace-page-switch-tests
    workspace_page_switch_test.cpp
)

target_link_libraries(creative-suite-main-editor-workspace-page-switch-tests PRIVATE
    creative-suite-main-editor-core
)

target_compile_features(creative-suite-main-editor-workspace-page-switch-tests PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(creative-suite-main-editor-workspace-page-switch-tests PRIVATE /W4 /permissive-)
else()
    target_compile_options(creative-suite-main-editor-workspace-page-switch-tests PRIVATE -Wall -Wextra -Wpedantic)
endif()
copy_ffmpeg_test_runtime(creative-suite-main-editor-workspace-page-switch-tests)
deploy_qt_test_runtime(creative-suite-main-editor-workspace-page-switch-tests)

add_creative_suite_test(
    NAME creative-suite-main-editor-workspace-page-switch
    COMMAND creative-suite-main-editor-workspace-page-switch-tests
)
set_tests_properties(creative-suite-main-editor-workspace-page-switch PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)

add_executable(creative-suite-main-editor-workspace-page-transition-tests
    workspace_page_transition_test.cpp
)

target_link_libraries(creative-suite-main-editor-workspace-page-transition-tests PRIVATE
    creative-suite-main-editor-core
)

target_compile_features(creative-suite-main-editor-workspace-page-transition-tests PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(creative-suite-main-editor-workspace-page-transition-tests PRIVATE /W4 /permissive-)
else()
    target_compile_options(creative-suite-main-editor-workspace-page-transition-tests PRIVATE -Wall -Wextra -Wpedantic)
endif()
copy_ffmpeg_test_runtime(creative-suite-main-editor-workspace-page-transition-tests)
deploy_qt_test_runtime(creative-suite-main-editor-workspace-page-transition-tests)

add_creative_suite_test(
    NAME creative-suite-main-editor-workspace-page-transition
    COMMAND creative-suite-main-editor-workspace-page-transition-tests
)
set_tests_properties(creative-suite-main-editor-workspace-page-transition PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)

preserve_video_editor_test_working_directory()

add_executable(creative-suite-main-editor-fusion-workspace-tests
    fusion_workspace_test.cpp
)
target_link_libraries(creative-suite-main-editor-fusion-workspace-tests PRIVATE
    creative-suite-main-editor-core)
target_compile_features(creative-suite-main-editor-fusion-workspace-tests PRIVATE cxx_std_20)
add_creative_suite_test(
    NAME creative-suite-main-editor-fusion-workspace
    COMMAND creative-suite-main-editor-fusion-workspace-tests)
set_tests_properties(creative-suite-main-editor-fusion-workspace PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
preserve_video_editor_test_working_directory()
add_executable(creative-suite-main-editor-render-queue-tests
    render_queue_model_test.cpp
)
target_link_libraries(creative-suite-main-editor-render-queue-tests PRIVATE
    creative-suite-main-editor-core
)
target_compile_features(creative-suite-main-editor-render-queue-tests PRIVATE cxx_std_20)
if(MSVC)
    target_compile_options(creative-suite-main-editor-render-queue-tests PRIVATE /W4 /permissive-)
else()
    target_compile_options(creative-suite-main-editor-render-queue-tests PRIVATE -Wall -Wextra -Wpedantic)
endif()
copy_ffmpeg_test_runtime(creative-suite-main-editor-render-queue-tests)
deploy_qt_test_runtime(creative-suite-main-editor-render-queue-tests)
add_creative_suite_test(
    NAME creative-suite-main-editor-render-queue
    COMMAND creative-suite-main-editor-render-queue-tests
)
set_tests_properties(creative-suite-main-editor-render-queue PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)

preserve_video_editor_test_working_directory()
add_executable(creative-suite-main-editor-render-export-tests
    render_export_test.cpp
)
target_include_directories(creative-suite-main-editor-render-export-tests PRIVATE ${PROJECT_SOURCE_DIR}/libs/media/tests)
target_link_libraries(creative-suite-main-editor-render-export-tests PRIVATE
    creative-suite-main-editor-core
)
if(TARGET creative-suite-image-editor-core)
    target_link_libraries(creative-suite-main-editor-render-export-tests PRIVATE creative-suite-image-editor-core)
    target_compile_definitions(creative-suite-main-editor-render-export-tests PRIVATE CREATIVE_SUITE_TEST_IMAGE_EDITOR_MASKS=1)
endif()
target_compile_features(creative-suite-main-editor-render-export-tests PRIVATE cxx_std_20)
if(MSVC)
    target_compile_options(creative-suite-main-editor-render-export-tests PRIVATE /W4 /permissive-)
else()
    target_compile_options(creative-suite-main-editor-render-export-tests PRIVATE -Wall -Wextra -Wpedantic)
endif()
copy_ffmpeg_test_runtime(creative-suite-main-editor-render-export-tests)
deploy_qt_test_runtime(creative-suite-main-editor-render-export-tests)
add_creative_suite_test(
    NAME creative-suite-main-editor-render-export
    COMMAND creative-suite-main-editor-render-export-tests
)
set_tests_properties(creative-suite-main-editor-render-export PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)
add_creative_suite_test(NAME creative-suite-main-editor-gpu-export SKIP_RETURN_CODE 77
    COMMAND creative-suite-main-editor-render-export-tests --native-gpu)
if(WIN32)
    set_tests_properties(creative-suite-main-editor-gpu-export PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=windows")
elseif(APPLE)
    set_tests_properties(creative-suite-main-editor-gpu-export PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=cocoa")
else()
    set_tests_properties(creative-suite-main-editor-gpu-export PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()

preserve_video_editor_test_working_directory()
add_executable(creative-suite-main-editor-edit-workspace-controller-tests
    edit_workspace_controller_test.cpp
)
target_link_libraries(creative-suite-main-editor-edit-workspace-controller-tests PRIVATE
    creative-suite-main-editor-core
)
target_compile_features(creative-suite-main-editor-edit-workspace-controller-tests PRIVATE cxx_std_20)
if(MSVC)
    target_compile_options(creative-suite-main-editor-edit-workspace-controller-tests PRIVATE /W4 /permissive-)
else()
    target_compile_options(creative-suite-main-editor-edit-workspace-controller-tests PRIVATE -Wall -Wextra -Wpedantic)
endif()
copy_ffmpeg_test_runtime(creative-suite-main-editor-edit-workspace-controller-tests)
deploy_qt_test_runtime(creative-suite-main-editor-edit-workspace-controller-tests)
add_creative_suite_test(
    NAME creative-suite-main-editor-edit-workspace-controller
    COMMAND creative-suite-main-editor-edit-workspace-controller-tests
)
set_tests_properties(creative-suite-main-editor-edit-workspace-controller PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)

preserve_video_editor_test_working_directory()
add_executable(creative-suite-main-editor-translation-catalog-tests
    translation_catalog_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../resources/translations.qrc)
target_link_libraries(creative-suite-main-editor-translation-catalog-tests PRIVATE
    creative-suite-main-editor-core
    creative-suite::translations)
target_compile_features(creative-suite-main-editor-translation-catalog-tests PRIVATE cxx_std_20)
add_dependencies(creative-suite-main-editor-translation-catalog-tests
    creative-suite-video-editor-translation-catalog)
deploy_qt_test_runtime(creative-suite-main-editor-translation-catalog-tests)
add_creative_suite_test(
    NAME creative-suite-main-editor-translation-catalog
    COMMAND creative-suite-main-editor-translation-catalog-tests)

add_creative_suite_test(NAME creative-suite-main-editor-vulkan-export SKIP_RETURN_CODE 77 COMMAND creative-suite-main-editor-render-export-tests --native-gpu --vulkan)
set_tests_properties(creative-suite-main-editor-vulkan-export PROPERTIES ENVIRONMENT "CREATIVE_SUITE_DISABLE_AUDIO_OUTPUT=1")

# Native acceptance additionally runs this with --require-gpu on Windows/NVIDIA.
add_creative_suite_test(NAME creative-suite-main-editor-vulkan-native-export SKIP_RETURN_CODE 77
    COMMAND creative-suite-main-editor-render-export-tests --vulkan --native-bridge-only)
set_tests_properties(creative-suite-main-editor-vulkan-native-export PROPERTIES TIMEOUT 180)

# Unconfirmed-consumer quarantine deliberately lives until this isolated process exits.
add_creative_suite_test(NAME creative-suite-main-editor-vulkan-native-retirement SKIP_RETURN_CODE 77
    COMMAND creative-suite-main-editor-render-export-tests --vulkan --native-retirement-only)
set_tests_properties(creative-suite-main-editor-vulkan-native-retirement PROPERTIES TIMEOUT 60)
find_package(Qt6 CONFIG REQUIRED COMPONENTS Test)
add_executable(creative-suite-main-editor-color-workspace-tests color_workspace_test.cpp)
target_link_libraries(creative-suite-main-editor-color-workspace-tests PRIVATE
    creative-suite-main-editor-core Qt6::Test)
target_compile_features(creative-suite-main-editor-color-workspace-tests PRIVATE cxx_std_20)
deploy_qt_test_runtime(creative-suite-main-editor-color-workspace-tests)
add_creative_suite_test(NAME creative-suite-main-editor-color-workspace
    COMMAND creative-suite-main-editor-color-workspace-tests)
set_tests_properties(creative-suite-main-editor-color-workspace PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen;CREATIVE_SUITE_DISABLE_AUDIO_OUTPUT=1")
