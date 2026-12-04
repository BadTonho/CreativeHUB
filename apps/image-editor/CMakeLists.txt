include(GNUInstallDirs)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 CONFIG REQUIRED COMPONENTS Core Gui Widgets OpenGLWidgets LinguistTools)

add_library(creative-suite-image-editor-core STATIC
    src/core/document/persistence/image_document_codec.cpp
    src/core/document/persistence/image_document_codec.h
    src/core/document/rendering/image_document_geometry.cpp
    src/core/document/rendering/image_document_geometry.h
    src/core/document/rendering/image_bucket_fill.cpp
    src/core/document/rendering/image_bucket_fill.h
    src/core/document/rendering/image_blur_stroke.cpp
    src/core/document/rendering/image_blur_stroke.h
    src/core/document/rendering/image_layer_outline.cpp
    src/core/document/rendering/image_layer_outline.h
    src/core/document/rendering/image_layer_blending.h
    src/core/document/rendering/image_linear_gradient.cpp
    src/core/document/rendering/image_linear_gradient.h
    src/core/document/editing/image_document_history.cpp
    src/core/document/editing/image_document_history.h
    src/core/document/editing/image_document_object_editor.cpp
    src/core/document/editing/image_document_object_editor.h
    src/core/document/rendering/image_interactive_raster_cache.cpp
    src/core/document/rendering/image_interactive_raster_cache.h
    src/core/document/rendering/image_document_renderer.cpp
    src/core/document/rendering/image_layer_raster_cache.cpp
    src/core/document/rendering/image_layer_raster_cache.h
    src/core/document/rendering/image_document_renderer.h
    src/core/document/image_document_utils.h
    src/core/document/editing/image_layer_mask_editor.cpp
    src/core/document/editing/image_layer_mask_editor.h
    src/core/document/editing/image_layer_stack_editor.cpp
    src/core/document/editing/image_layer_stack_editor.h
    src/core/document/import_export/image_exporter.h
    src/core/document/import_export/image_exporter.cpp
    src/core/document/import_export/image_raster_import.cpp
    src/core/document/import_export/image_raster_import.h
    src/core/document/image_document_store.cpp
    src/core/document/image_document_store.h
    src/core/document/image_layer_clipping.h
    src/core/document/image_document_session.cpp
    src/core/document/image_document_session.h
    src/core/diagnostics/image_editor_logger.cpp
    src/core/diagnostics/image_editor_logger.h
    src/core/diagnostics/image_editor_performance_metrics.cpp
    src/core/diagnostics/image_editor_performance_metrics.h
    src/core/diagnostics/image_editor_performance_log.cpp
    src/core/diagnostics/image_editor_performance_log.h
    src/core/recovery/recovery_store.cpp
    src/core/recovery/recovery_store.h
)

target_include_directories(creative-suite-image-editor-core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/document
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/diagnostics
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/recovery
)

target_link_libraries(creative-suite-image-editor-core PUBLIC
    creative-suite::composition
    Qt6::Core
    Qt6::Gui
)

target_compile_features(creative-suite-image-editor-core PUBLIC cxx_std_20)

add_library(creative-suite-image-editor-rendering STATIC
    src/ui/rendering/image_render_controller.cpp
    src/ui/rendering/image_render_controller.h
    src/ui/canvas/image_gpu_presenter.cpp
    src/ui/canvas/image_gpu_presenter.h)
target_link_libraries(creative-suite-image-editor-rendering PUBLIC
    creative-suite-image-editor-core creative-suite::composition-opengl Qt6::OpenGLWidgets)
target_compile_features(creative-suite-image-editor-rendering PUBLIC cxx_std_20)

add_executable(creative-suite-image-editor
    src/app/main.cpp
    src/update_ui/update_center.cpp
    src/update_ui/update_center.h
    src/update_ui/update_dialog.cpp
    src/update_ui/update_dialog.h
    resources/app_icon.qrc
    resources/translations.qrc
    src/ui/windows/image_editor_window.cpp
    src/ui/windows/image_editor_window.h
    src/ui/diagnostics/performance_metrics_panel.cpp
    src/ui/diagnostics/performance_metrics_panel.h
    src/ui/export/image_export_controller.cpp
    src/ui/export/image_export_controller.h
    src/ui/export/image_export_worker.cpp
    src/ui/export/image_export_worker.h
    src/ui/import/image_import_controller.cpp
    src/ui/import/image_import_controller.h
    src/ui/dialogs/image_export_dialog.cpp
    src/ui/dialogs/image_export_dialog.h
    src/ui/dialogs/new_canvas_dialog.cpp
    src/ui/dialogs/new_canvas_dialog.h
    src/ui/dialogs/canvas_size_dialog.cpp
    src/ui/dialogs/canvas_size_dialog.h
    src/ui/dialogs/shortcut_settings_dialog.cpp
    src/ui/dialogs/shortcut_settings_dialog.h
    src/ui/canvas/image_canvas.cpp
    src/ui/canvas/image_canvas.h
    src/ui/tools/brush/brush_tool.cpp
    src/ui/tools/brush/brush_tool.h
    src/ui/tools/brush/paint_tool.cpp
    src/ui/tools/brush/paint_tool.h
    src/ui/tools/brush/eraser_tool.cpp
    src/ui/tools/brush/eraser_tool.h
    src/ui/tools/bucket_fill/bucket_fill_tool.cpp
    src/ui/tools/bucket_fill/bucket_fill_tool.h
    src/ui/tools/magic_wand/magic_wand_tool.cpp
    src/ui/tools/magic_wand/magic_wand_tool.h
    src/ui/tools/magic_wand/magic_wand_config.h
    src/ui/tools/gradient/linear_gradient_tool.cpp
    src/ui/tools/gradient/linear_gradient_tool.h
    src/ui/tools/blur/blur_tool.cpp
    src/ui/tools/blur/blur_tool.h
    src/ui/tools/crop/crop_tool.cpp
    src/ui/tools/crop/crop_tool.h
    src/ui/tools/eyedropper/eyedropper_tool.cpp
    src/ui/tools/eyedropper/eyedropper_tool.h
    src/ui/tools/selection/area_selection_tool.cpp
    src/ui/tools/selection/area_selection_tool.h
    src/ui/tools/lasso/lasso_tool.cpp
    src/ui/tools/lasso/lasso_tool.h
    src/ui/tools/selection/object/object_selection_tool.cpp
    src/ui/tools/selection/object/object_selection_tool.h
    src/ui/tools/shapes/shape_tool.cpp
    src/ui/tools/shapes/shape_tool.h
    src/ui/tools/shapes/shape_palette.cpp
    src/ui/tools/shapes/shape_palette.h
    src/ui/tools/text/text_tool.cpp
    src/ui/tools/text/text_tool.h
    src/ui/tools/options/image_tool_options_bar.cpp
    src/ui/tools/options/image_tool_options_bar.h
    src/ui/tools/tool_sidebar.cpp
    src/ui/tools/tool_sidebar.h
    src/ui/layers/layer_panel.cpp
    src/ui/layers/layer_panel.h
)

target_include_directories(creative-suite-image-editor PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/app
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ui/canvas
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ui/dialogs
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ui/export
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ui/import
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ui/windows
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ui/tools
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ui/layers
)

target_link_libraries(creative-suite-image-editor PRIVATE
    creative-suite-image-editor-rendering
    creative-suite::translations
    creative-suite::shortcuts
    creative-suite::updater
    creative-suite::system-monitor
    Qt6::Widgets
)
target_compile_definitions(creative-suite-image-editor PRIVATE
    CREATIVE_SUITE_APP_VERSION="${CREATIVE_SUITE_VERSION_IMAGE_EDITOR}")

target_compile_features(creative-suite-image-editor PRIVATE cxx_std_20)

file(GLOB_RECURSE IMAGE_EDITOR_TRANSLATION_INPUTS CONFIGURE_DEPENDS
    LIST_DIRECTORIES FALSE
    "${CMAKE_CURRENT_SOURCE_DIR}/src/ui/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/ui/*.h"
)
list(APPEND IMAGE_EDITOR_TRANSLATION_INPUTS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/app/main.cpp")

set(IMAGE_EDITOR_TRANSLATION_TS "${CMAKE_SOURCE_DIR}/languages/image-editor/pt_BR.ts")
set(IMAGE_EDITOR_TRANSLATION_QM "${CMAKE_SOURCE_DIR}/languages/image-editor/pt_BR.qm")
set(IMAGE_EDITOR_GENERATED_TRANSLATION_QM
    "${CMAKE_CURRENT_BINARY_DIR}/translations/image-editor/pt_BR.qm")
add_custom_command(
    OUTPUT "${IMAGE_EDITOR_GENERATED_TRANSLATION_QM}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory
            "${CMAKE_CURRENT_BINARY_DIR}/translations/image-editor"
    COMMAND "$<TARGET_FILE:Qt6::lrelease>" "${IMAGE_EDITOR_TRANSLATION_TS}"
            -qm "${IMAGE_EDITOR_GENERATED_TRANSLATION_QM}"
    DEPENDS "${IMAGE_EDITOR_TRANSLATION_TS}"
    VERBATIM
)
add_custom_target(creative-suite-image-editor-translation-catalog
    COMMAND "${CMAKE_COMMAND}" -E compare_files
            "${IMAGE_EDITOR_GENERATED_TRANSLATION_QM}"
            "${IMAGE_EDITOR_TRANSLATION_QM}"
    DEPENDS "${IMAGE_EDITOR_GENERATED_TRANSLATION_QM}"
            "${IMAGE_EDITOR_TRANSLATION_QM}"
    COMMENT "Checking that the tracked Image Editor catalog matches its TS source"
    VERBATIM
)
add_dependencies(creative-suite-image-editor creative-suite-image-editor-translation-catalog)

add_custom_target(update-image-editor-translations
    COMMAND "$<TARGET_FILE:Qt6::lupdate>" -no-obsolete -target-language pt_BR
            ${IMAGE_EDITOR_TRANSLATION_INPUTS}
            -ts "${IMAGE_EDITOR_TRANSLATION_TS}"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    COMMENT "Updating the Image Editor translation source"
    VERBATIM
)

if(MSVC)
    target_compile_options(creative-suite-image-editor-core PRIVATE /W4 /permissive-)
    target_compile_options(creative-suite-image-editor PRIVATE /W4 /permissive-)
else()
    target_compile_options(creative-suite-image-editor-core PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(creative-suite-image-editor PRIVATE -Wall -Wextra -Wpedantic)
endif()

set_target_properties(creative-suite-image-editor PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)

if(WIN32)
    set(APP_ICON_FILE "${CMAKE_SOURCE_DIR}/docs/assets/app-icons/image-editor.ico")
    set(APP_PRODUCT_NAME "Image Editor")
    set(APP_INTERNAL_ID "image-editor")
    set(APP_EXECUTABLE_NAME "creative-suite-image-editor.exe")
    set(APP_VERSION_STRING "${CREATIVE_SUITE_VERSION_IMAGE_EDITOR}")
    string(REPLACE "." "," APP_FILE_VERSION "${APP_VERSION_STRING}.0")
    configure_file(
        "${CMAKE_SOURCE_DIR}/cmake/windows_app_icon.rc.in"
        "${CMAKE_CURRENT_BINARY_DIR}/image_editor_app_icon.rc"
        @ONLY
    )
    target_sources(creative-suite-image-editor PRIVATE
        "${CMAKE_CURRENT_BINARY_DIR}/image_editor_app_icon.rc"
    )
endif()

install(TARGETS creative-suite-image-editor COMPONENT image-editor
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_generate_deploy_app_script(
    TARGET creative-suite-image-editor
    OUTPUT_SCRIPT image_editor_deploy_script
    NO_TRANSLATIONS
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${image_editor_deploy_script} COMPONENT image-editor)

if(WIN32)
    set(CREATIVE_SUITE_QT_IMAGEFORMATS_PLUGIN_DIR "" CACHE PATH
        "Directory containing Qt image format plugins qwebp and qtiff for the active Qt build")

    get_target_property(QT_IMAGE_CORE_DLL Qt6::Core IMPORTED_LOCATION_RELEASE)
    if(NOT QT_IMAGE_CORE_DLL)
        get_target_property(QT_IMAGE_CORE_DLL Qt6::Core IMPORTED_LOCATION)
    endif()
    get_filename_component(QT_IMAGE_BIN_DIR "${QT_IMAGE_CORE_DLL}" DIRECTORY)
    find_program(QT_IMAGE_DEPLOY_TOOL windeployqt HINTS "${QT_IMAGE_BIN_DIR}" REQUIRED)

    if(NOT CREATIVE_SUITE_QT_IMAGEFORMATS_PLUGIN_DIR)
        set(_qt_imageformats_candidates
            "${QT_IMAGE_BIN_DIR}/../Qt6/plugins/imageformats"
            "${QT_IMAGE_BIN_DIR}/../plugins/imageformats")
        if(VCPKG_INSTALLED_DIR)
            if(VCPKG_TARGET_TRIPLET)
                list(APPEND _qt_imageformats_candidates
                    "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/Qt6/plugins/imageformats"
                    "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/plugins/imageformats")
            endif()
            list(APPEND _qt_imageformats_candidates
                "${VCPKG_INSTALLED_DIR}/Qt6/plugins/imageformats"
                "${VCPKG_INSTALLED_DIR}/plugins/imageformats")
        endif()
        foreach(_prefix IN LISTS CMAKE_PREFIX_PATH)
            list(APPEND _qt_imageformats_candidates
                "${_prefix}/Qt6/plugins/imageformats"
                "${_prefix}/plugins/imageformats")
        endforeach()
        foreach(_candidate IN LISTS _qt_imageformats_candidates)
            if(EXISTS "${_candidate}/qwebp.dll"
                    AND EXISTS "${_candidate}/qtiff.dll")
                set(CREATIVE_SUITE_QT_IMAGEFORMATS_PLUGIN_DIR "${_candidate}")
                break()
            endif()
        endforeach()
    endif()

    foreach(_plugin IN ITEMS qwebp.dll qtiff.dll)
        if(NOT EXISTS "${CREATIVE_SUITE_QT_IMAGEFORMATS_PLUGIN_DIR}/${_plugin}")
            message(FATAL_ERROR
                "Required Qt image format plugin '${_plugin}' was not found in "
                "'${CREATIVE_SUITE_QT_IMAGEFORMATS_PLUGIN_DIR}'. Install the "
                "Qt Image Formats add-on matching the active Qt version and "
                "MSVC runtime, or set CREATIVE_SUITE_QT_IMAGEFORMATS_PLUGIN_DIR.")
        endif()
    endforeach()

    set(_creative_suite_has_debug_qt_imageformats OFF)
    if(EXISTS "${CREATIVE_SUITE_QT_IMAGEFORMATS_PLUGIN_DIR}/qwebpd.dll"
            AND EXISTS "${CREATIVE_SUITE_QT_IMAGEFORMATS_PLUGIN_DIR}/qtiffd.dll")
        set(_creative_suite_has_debug_qt_imageformats ON)
    endif()

    # vcpkg builds the plugins against separate codec DLLs, which windeployqt does
    # not follow from a plugin. The official Qt plugins are self-contained, so
    # nothing matches there.
    file(GLOB _creative_suite_imageformat_runtime_dlls
        "${QT_IMAGE_BIN_DIR}/jpeg*.dll"
        "${QT_IMAGE_BIN_DIR}/libsharpyuv*.dll"
        "${QT_IMAGE_BIN_DIR}/libwebp*.dll"
        "${QT_IMAGE_BIN_DIR}/liblzma*.dll"
        "${QT_IMAGE_BIN_DIR}/tiff*.dll")

    function(creative_suite_deploy_qt_imageformat_plugins target_name)
        if(_creative_suite_imageformat_runtime_dlls)
            add_custom_command(TARGET "${target_name}" POST_BUILD
                COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                    ${_creative_suite_imageformat_runtime_dlls}
                    "$<TARGET_FILE_DIR:${target_name}>"
                VERBATIM
            )
        endif()
        add_custom_command(TARGET "${target_name}" POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E make_directory
                "$<TARGET_FILE_DIR:${target_name}>/imageformats"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "$<IF:$<AND:$<CONFIG:Debug>,$<BOOL:${_creative_suite_has_debug_qt_imageformats}>>,${CREATIVE_SUITE_QT_IMAGEFORMATS_PLUGIN_DIR}/qwebpd.dll,${CREATIVE_SUITE_QT_IMAGEFORMATS_PLUGIN_DIR}/qwebp.dll>"
                "$<IF:$<AND:$<CONFIG:Debug>,$<BOOL:${_creative_suite_has_debug_qt_imageformats}>>,${CREATIVE_SUITE_QT_IMAGEFORMATS_PLUGIN_DIR}/qtiffd.dll,${CREATIVE_SUITE_QT_IMAGEFORMATS_PLUGIN_DIR}/qtiff.dll>"
                "$<TARGET_FILE_DIR:${target_name}>/imageformats"
            VERBATIM
        )
    endfunction()

    add_custom_command(TARGET creative-suite-image-editor POST_BUILD
        COMMAND "${QT_IMAGE_DEPLOY_TOOL}"
            --no-translations
            --no-compiler-runtime
            --add-plugin-types imageformats
            "$<TARGET_FILE:creative-suite-image-editor>"
        VERBATIM
    )
    creative_suite_deploy_qt_imageformat_plugins(creative-suite-image-editor)

    install(FILES
        "${CREATIVE_SUITE_QT_IMAGEFORMATS_PLUGIN_DIR}/qwebp.dll"
        "${CREATIVE_SUITE_QT_IMAGEFORMATS_PLUGIN_DIR}/qtiff.dll"
        COMPONENT image-editor
        DESTINATION plugins/imageformats
        CONFIGURATIONS Release RelWithDebInfo MinSizeRel
    )
    install(FILES
        "${CREATIVE_SUITE_QT_IMAGEFORMATS_PLUGIN_DIR}/qwebpd.dll"
        "${CREATIVE_SUITE_QT_IMAGEFORMATS_PLUGIN_DIR}/qtiffd.dll"
        COMPONENT image-editor
        DESTINATION plugins/imageformats
        CONFIGURATIONS Debug
    )
endif()

add_executable(creative-suite-image-editor-benchmark
    tools/image_editor_benchmark.cpp
)
target_link_libraries(creative-suite-image-editor-benchmark PRIVATE
    creative-suite-image-editor-core
    creative-suite::system-monitor
    Qt6::Gui
)
target_compile_definitions(creative-suite-image-editor-benchmark PRIVATE
    CREATIVE_SUITE_APP_VERSION="${CREATIVE_SUITE_VERSION_IMAGE_EDITOR}")
target_compile_features(creative-suite-image-editor-benchmark PRIVATE cxx_std_20)
if(MSVC)
    target_compile_options(creative-suite-image-editor-benchmark PRIVATE /W4 /permissive-)
else()
    target_compile_options(creative-suite-image-editor-benchmark PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(BUILD_TESTING)
    find_package(Qt6 CONFIG REQUIRED COMPONENTS Test)
    add_subdirectory(tests)
endif()

if(BUILD_TESTING)
    add_executable(creative-suite-image-editor-interactive-benchmark tests/image_editor_interactive_benchmark.cpp)
    target_link_libraries(creative-suite-image-editor-interactive-benchmark PRIVATE creative-suite-image-editor-rendering creative-suite::system-monitor)
    if(WIN32)
        add_custom_command(TARGET creative-suite-image-editor-interactive-benchmark POST_BUILD
            COMMAND "${QT_IMAGE_DEPLOY_TOOL}" --no-translations --no-compiler-runtime "$<TARGET_FILE:creative-suite-image-editor-interactive-benchmark>" VERBATIM)
    endif()
endif()

# Unified builds can retain the optional video adapter in Debug. Deploy its
# existing runtime through the shared helper; image-only builds need no FFmpeg.
if(COMMAND creative_suite_deploy_media_runtime)
    foreach(raster_runtime_target IN ITEMS creative-suite-image-editor
            creative-suite-image-editor-interactive-benchmark)
        if(TARGET ${raster_runtime_target})
            creative_suite_deploy_media_runtime(${raster_runtime_target})
        endif()
    endforeach()
endif()
