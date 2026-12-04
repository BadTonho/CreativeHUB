add_executable(creative-suite-image-editor-curves-tests image_editor_curves_test.cpp)
target_link_libraries(creative-suite-image-editor-curves-tests PRIVATE creative-suite-image-editor-core Qt6::Test)
target_compile_features(creative-suite-image-editor-curves-tests PRIVATE cxx_std_20)

add_executable(creative-suite-image-editor-levels-tests image_editor_levels_test.cpp)
target_link_libraries(creative-suite-image-editor-levels-tests PRIVATE creative-suite-image-editor-core Qt6::Test)
target_compile_features(creative-suite-image-editor-levels-tests PRIVATE cxx_std_20)

add_executable(creative-suite-image-editor-hue-saturation-tests image_editor_hue_saturation_test.cpp)
target_link_libraries(creative-suite-image-editor-hue-saturation-tests PRIVATE creative-suite-image-editor-core Qt6::Test)
target_compile_features(creative-suite-image-editor-hue-saturation-tests PRIVATE cxx_std_20)

add_executable(creative-suite-image-editor-exposure-tests image_editor_exposure_test.cpp)
target_link_libraries(creative-suite-image-editor-exposure-tests PRIVATE creative-suite-image-editor-core Qt6::Test)
target_compile_features(creative-suite-image-editor-exposure-tests PRIVATE cxx_std_20)

add_executable(creative-suite-image-editor-invert-tests image_editor_invert_test.cpp)
target_link_libraries(creative-suite-image-editor-invert-tests PRIVATE creative-suite-image-editor-core Qt6::Test)
target_compile_features(creative-suite-image-editor-invert-tests PRIVATE cxx_std_20)

add_executable(creative-suite-image-editor-gradient-map-tests image_editor_gradient_map_test.cpp)
target_link_libraries(creative-suite-image-editor-gradient-map-tests PRIVATE creative-suite-image-editor-core Qt6::Test)
target_compile_features(creative-suite-image-editor-gradient-map-tests PRIVATE cxx_std_20)
add_creative_suite_test(NAME creative-suite-image-editor-gradient-map COMMAND creative-suite-image-editor-gradient-map-tests -o -,txt)
set_tests_properties(creative-suite-image-editor-gradient-map PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

add_executable(creative-suite-image-editor-blend-tests image_editor_blend_test.cpp)
target_link_libraries(creative-suite-image-editor-blend-tests PRIVATE creative-suite-image-editor-core Qt6::Test)
target_compile_features(creative-suite-image-editor-blend-tests PRIVATE cxx_std_20)
add_creative_suite_test(NAME creative-suite-image-editor-blend COMMAND creative-suite-image-editor-blend-tests -o -,txt)
set_tests_properties(creative-suite-image-editor-blend PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

add_executable(creative-suite-image-editor-clipping-tests image_editor_clipping_test.cpp)
target_link_libraries(creative-suite-image-editor-clipping-tests PRIVATE creative-suite-image-editor-core Qt6::Test)
target_compile_features(creative-suite-image-editor-clipping-tests PRIVATE cxx_std_20)
add_creative_suite_test(NAME creative-suite-image-editor-clipping COMMAND creative-suite-image-editor-clipping-tests -o -,txt)
set_tests_properties(creative-suite-image-editor-clipping PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

add_executable(creative-suite-image-editor-outline-tests image_editor_outline_test.cpp)
target_link_libraries(creative-suite-image-editor-outline-tests PRIVATE creative-suite-image-editor-core Qt6::Test)
target_compile_features(creative-suite-image-editor-outline-tests PRIVATE cxx_std_20)
add_creative_suite_test(NAME creative-suite-image-editor-outline COMMAND creative-suite-image-editor-outline-tests -o -,txt)
set_tests_properties(creative-suite-image-editor-outline PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

add_executable(creative-suite-image-editor-core-tests
    image_editor_core_test.cpp
)

add_executable(creative-suite-image-editor-bucket-fill-tests
    image_editor_bucket_fill_test.cpp
)
target_link_libraries(creative-suite-image-editor-bucket-fill-tests PRIVATE
    creative-suite-image-editor-core Qt6::Test)
target_compile_features(creative-suite-image-editor-bucket-fill-tests PRIVATE cxx_std_20)
add_creative_suite_test(
    NAME creative-suite-image-editor-bucket-fill
    COMMAND creative-suite-image-editor-bucket-fill-tests)
set_tests_properties(creative-suite-image-editor-bucket-fill PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

add_executable(creative-suite-image-editor-gradient-tests
    image_editor_gradient_test.cpp
)
target_link_libraries(creative-suite-image-editor-gradient-tests PRIVATE
    creative-suite-image-editor-core Qt6::Test)
target_compile_features(creative-suite-image-editor-gradient-tests PRIVATE cxx_std_20)
add_creative_suite_test(
    NAME creative-suite-image-editor-gradient
    COMMAND creative-suite-image-editor-gradient-tests)
set_tests_properties(creative-suite-image-editor-gradient PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

add_executable(creative-suite-image-editor-blur-tests
    image_editor_blur_test.cpp
)
target_link_libraries(creative-suite-image-editor-blur-tests PRIVATE
    creative-suite-image-editor-core Qt6::Test)
target_compile_features(creative-suite-image-editor-blur-tests PRIVATE cxx_std_20)
add_creative_suite_test(
    NAME creative-suite-image-editor-blur
    COMMAND creative-suite-image-editor-blur-tests)
set_tests_properties(creative-suite-image-editor-blur PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

target_link_libraries(creative-suite-image-editor-core-tests PRIVATE
    creative-suite-image-editor-core
    Qt6::Test
)
target_compile_features(creative-suite-image-editor-core-tests PRIVATE cxx_std_20)

add_creative_suite_test(
    NAME creative-suite-image-editor-core
    COMMAND creative-suite-image-editor-core-tests)
set_tests_properties(creative-suite-image-editor-core PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)

add_executable(creative-suite-image-editor-performance-tests
    image_editor_performance_test.cpp
)
target_link_libraries(creative-suite-image-editor-performance-tests PRIVATE
    creative-suite-image-editor-core
    Qt6::Test
)
target_compile_features(creative-suite-image-editor-performance-tests PRIVATE cxx_std_20)
add_dependencies(creative-suite-image-editor-performance-tests
    creative-suite-image-editor-benchmark)
add_creative_suite_test(
    NAME creative-suite-image-editor-performance
    COMMAND creative-suite-image-editor-performance-tests)

add_creative_suite_test(
    NAME creative-suite-image-editor-benchmark-report
    COMMAND "${CMAKE_COMMAND}"
        "-DBENCHMARK_EXECUTABLE=$<TARGET_FILE:creative-suite-image-editor-benchmark>"
        "-DOUTPUT_ROOT=${CMAKE_BINARY_DIR}/ctest-temp"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/verify_image_editor_benchmark.cmake")

add_executable(creative-suite-image-editor-mask-tests image_editor_mask_test.cpp)
add_executable(creative-suite-image-editor-raster-tests image_editor_raster_test.cpp)
target_link_libraries(creative-suite-image-editor-raster-tests PRIVATE creative-suite-image-editor-core Qt6::Test)
target_compile_features(creative-suite-image-editor-raster-tests PRIVATE cxx_std_20)
add_creative_suite_test(NAME creative-suite-image-editor-raster COMMAND creative-suite-image-editor-raster-tests)
set_tests_properties(creative-suite-image-editor-raster PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
target_link_libraries(creative-suite-image-editor-mask-tests PRIVATE
    creative-suite-image-editor-core Qt6::Test)
target_compile_features(creative-suite-image-editor-mask-tests PRIVATE cxx_std_20)
add_creative_suite_test(
    NAME creative-suite-image-editor-masks
    COMMAND creative-suite-image-editor-mask-tests)
set_tests_properties(creative-suite-image-editor-masks PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

add_executable(creative-suite-image-editor-format-tests
    image_editor_format_test.cpp
)
target_link_libraries(creative-suite-image-editor-format-tests PRIVATE
    creative-suite-image-editor-core
    Qt6::Core
    Qt6::Gui
)
target_compile_features(creative-suite-image-editor-format-tests PRIVATE cxx_std_20)
add_creative_suite_test(
    NAME creative-suite-image-editor-image-formats
    COMMAND creative-suite-image-editor-format-tests)

if(WIN32)
    add_dependencies(
        creative-suite-image-editor-format-tests
        creative-suite-image-editor)
    add_creative_suite_test(
        NAME creative-suite-image-editor-deployed-image-formats
        COMMAND creative-suite-image-editor-format-tests
            --plugin-root "$<TARGET_FILE_DIR:creative-suite-image-editor>")
endif()

add_executable(creative-suite-image-editor-ui-tests
    image_editor_ui_test.cpp
    image_editor_mask_ui_test.cpp
    image_editor_raster_ui_test.cpp
    image_editor_deletion_ui_test.cpp
    image_editor_outline_ui_test.cpp
    image_editor_clipping_ui_test.cpp
    image_editor_blend_ui_test.cpp
    image_editor_gradient_map_ui_test.cpp
    image_editor_exposure_ui_test.cpp
    image_editor_hue_saturation_ui_test.cpp
    image_editor_levels_ui_test.cpp
    image_editor_curves_ui_test.cpp
    ../src/ui/windows/image_editor_window.cpp
    ../src/ui/windows/image_editor_window.h
    ../src/ui/diagnostics/performance_metrics_panel.cpp
    ../src/ui/diagnostics/performance_metrics_panel.h
    ../src/ui/export/image_export_controller.cpp
    ../src/ui/export/image_export_controller.h
    ../src/ui/export/image_export_worker.cpp
    ../src/ui/export/image_export_worker.h
    ../src/ui/import/image_import_controller.cpp
    ../src/ui/import/image_import_controller.h
    ../src/ui/dialogs/new_canvas_dialog.cpp
    ../src/ui/dialogs/new_canvas_dialog.h
    ../src/ui/dialogs/canvas_size_dialog.cpp
    ../src/ui/dialogs/canvas_size_dialog.h
    ../src/ui/dialogs/image_export_dialog.cpp
    ../src/ui/dialogs/image_export_dialog.h
    ../src/ui/dialogs/shortcut_settings_dialog.cpp
    ../src/ui/dialogs/shortcut_settings_dialog.h
    ../src/ui/canvas/image_canvas.cpp
    ../src/ui/canvas/image_canvas.h
    ../src/ui/tools/brush/brush_tool.cpp
    ../src/ui/tools/brush/brush_tool.h
    ../src/ui/tools/brush/paint_tool.cpp
    ../src/ui/tools/brush/paint_tool.h
    ../src/ui/tools/brush/eraser_tool.cpp
    ../src/ui/tools/brush/eraser_tool.h
    ../src/ui/tools/bucket_fill/bucket_fill_tool.cpp
    ../src/ui/tools/bucket_fill/bucket_fill_tool.h
    ../src/ui/tools/magic_wand/magic_wand_tool.cpp
    ../src/ui/tools/magic_wand/magic_wand_tool.h
    ../src/ui/tools/magic_wand/magic_wand_config.h
    ../src/ui/tools/gradient/linear_gradient_tool.cpp
    ../src/ui/tools/gradient/linear_gradient_tool.h
    ../src/ui/tools/blur/blur_tool.cpp
    ../src/ui/tools/blur/blur_tool.h
    ../src/ui/tools/crop/crop_tool.cpp
    ../src/ui/tools/crop/crop_tool.h
    ../src/ui/tools/eyedropper/eyedropper_tool.cpp
    ../src/ui/tools/eyedropper/eyedropper_tool.h
    ../src/ui/tools/selection/area_selection_tool.cpp
    ../src/ui/tools/selection/area_selection_tool.h
    ../src/ui/tools/lasso/lasso_tool.cpp
    ../src/ui/tools/lasso/lasso_tool.h
    ../src/ui/tools/selection/object/object_selection_tool.cpp
    ../src/ui/tools/selection/object/object_selection_tool.h
    ../src/ui/tools/shapes/shape_tool.cpp
    ../src/ui/tools/shapes/shape_tool.h
    ../src/ui/tools/shapes/shape_palette.cpp
    ../src/ui/tools/shapes/shape_palette.h
    ../src/ui/tools/text/text_tool.cpp
    ../src/ui/tools/text/text_tool.h
    ../src/ui/tools/options/image_tool_options_bar.cpp
    ../src/ui/tools/options/image_tool_options_bar.h
    ../src/ui/tools/tool_sidebar.cpp
    ../src/ui/tools/tool_sidebar.h
    ../src/ui/layers/layer_panel.cpp
    ../src/ui/layers/layer_panel.h
)
target_include_directories(creative-suite-image-editor-ui-tests PRIVATE
    ../src/ui/canvas
    ../src/ui/dialogs
    ../src/ui/export
    ../src/ui/import
    ../src/ui/windows
    ../src/ui/tools
    ../src/ui/layers
)
target_link_libraries(creative-suite-image-editor-ui-tests PRIVATE
    creative-suite-image-editor-rendering
    creative-suite::translations
    creative-suite::shortcuts
    creative-suite::system-monitor
    Qt6::Widgets
    Qt6::Test
)
target_compile_features(creative-suite-image-editor-ui-tests PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(creative-suite-image-editor-mask-tests PRIVATE /W4 /permissive-)
    target_compile_options(creative-suite-image-editor-core-tests PRIVATE /W4 /permissive-)
    target_compile_options(creative-suite-image-editor-gradient-tests PRIVATE /W4 /permissive-)
    target_compile_options(creative-suite-image-editor-blur-tests PRIVATE /W4 /permissive-)
    target_compile_options(creative-suite-image-editor-ui-tests PRIVATE /W4 /permissive-)
else()
    target_compile_options(creative-suite-image-editor-mask-tests PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(creative-suite-image-editor-core-tests PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(creative-suite-image-editor-gradient-tests PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(creative-suite-image-editor-blur-tests PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(creative-suite-image-editor-ui-tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_creative_suite_test(
    NAME creative-suite-image-editor-ui
    COMMAND creative-suite-image-editor-ui-tests)
set_tests_properties(creative-suite-image-editor-ui PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)

add_executable(creative-suite-image-editor-translation-tests
    image_editor_translation_test.cpp
    ../resources/translations.qrc
)
set(IMAGE_EDITOR_TRANSLATION_TEST_DOWNLOADED_QM
    "${CMAKE_CURRENT_BINARY_DIR}/fixtures/image_editor_downloaded_pt_BR.qm")
add_custom_command(
    OUTPUT "${IMAGE_EDITOR_TRANSLATION_TEST_DOWNLOADED_QM}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory
        "${CMAKE_CURRENT_BINARY_DIR}/fixtures"
    COMMAND "$<TARGET_FILE:Qt6::lrelease>"
        "${CMAKE_CURRENT_SOURCE_DIR}/fixtures/image_editor_downloaded.ts"
        -qm "${IMAGE_EDITOR_TRANSLATION_TEST_DOWNLOADED_QM}"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/fixtures/image_editor_downloaded.ts"
    VERBATIM
)
add_custom_target(creative-suite-image-editor-translation-test-fixture
    DEPENDS "${IMAGE_EDITOR_TRANSLATION_TEST_DOWNLOADED_QM}")
add_dependencies(creative-suite-image-editor-translation-tests
    creative-suite-image-editor-translation-test-fixture)
target_link_libraries(creative-suite-image-editor-translation-tests PRIVATE
    creative-suite::translations
    Qt6::Core
)
target_include_directories(creative-suite-image-editor-translation-tests PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../src/ui"
    "${PROJECT_SOURCE_DIR}/cmake/test_support"
)
target_compile_features(creative-suite-image-editor-translation-tests PRIVATE cxx_std_20)
target_compile_definitions(creative-suite-image-editor-translation-tests PRIVATE
    IMAGE_EDITOR_TRANSLATION_TEST_DOWNLOADED_QM="${IMAGE_EDITOR_TRANSLATION_TEST_DOWNLOADED_QM}")
add_dependencies(creative-suite-image-editor-translation-tests
    creative-suite-image-editor-translation-catalog)
add_creative_suite_test(
    NAME creative-suite-image-editor-translation-catalog
    COMMAND creative-suite-image-editor-translation-tests)
set_tests_properties(creative-suite-image-editor-translation-catalog PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)

add_creative_suite_test(
    NAME creative-suite-image-editor-bucket-fill-ui
    COMMAND creative-suite-image-editor-ui-tests --bucket-fill-only)
set_tests_properties(creative-suite-image-editor-bucket-fill-ui PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)
add_creative_suite_test(
    NAME creative-suite-image-editor-gradient-ui
    COMMAND creative-suite-image-editor-ui-tests --gradient-only)
set_tests_properties(creative-suite-image-editor-gradient-ui PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)
add_creative_suite_test(
    NAME creative-suite-image-editor-blur-ui
    COMMAND creative-suite-image-editor-ui-tests --blur-only)
set_tests_properties(creative-suite-image-editor-blur-ui PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)
add_creative_suite_test(
    NAME creative-suite-image-editor-area-selection-ui
    COMMAND creative-suite-image-editor-ui-tests --area-selection-only)
set_tests_properties(creative-suite-image-editor-area-selection-ui PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)
add_creative_suite_test(
    NAME creative-suite-image-editor-magic-wand-ui
    COMMAND creative-suite-image-editor-ui-tests --magic-wand-only)
set_tests_properties(creative-suite-image-editor-magic-wand-ui PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)
add_creative_suite_test(
    NAME creative-suite-image-editor-brush-size-ui
    COMMAND creative-suite-image-editor-ui-tests --brush-size-only)
set_tests_properties(creative-suite-image-editor-brush-size-ui PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)
add_creative_suite_test(
    NAME creative-suite-image-editor-window-close
    COMMAND creative-suite-image-editor-ui-tests --window-close-tabs)
set_tests_properties(creative-suite-image-editor-window-close PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)

if(WIN32)
    target_link_libraries(creative-suite-image-editor-ui-tests PRIVATE user32)
    add_creative_suite_test(
        NAME creative-suite-image-editor-native-text
        COMMAND creative-suite-image-editor-ui-tests --text-layout-only)
    set_tests_properties(creative-suite-image-editor-native-text PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=windows"
    )
endif()

add_executable(creative-suite-image-editor-export-ui-tests
    image_editor_export_ui_test.cpp
    ../src/ui/windows/image_editor_window.cpp
    ../src/ui/windows/image_editor_window.h
    ../src/ui/diagnostics/performance_metrics_panel.cpp
    ../src/ui/diagnostics/performance_metrics_panel.h
    ../src/ui/export/image_export_controller.cpp
    ../src/ui/export/image_export_controller.h
    ../src/ui/export/image_export_worker.cpp
    ../src/ui/export/image_export_worker.h
    ../src/ui/import/image_import_controller.cpp
    ../src/ui/import/image_import_controller.h
    ../src/ui/dialogs/new_canvas_dialog.cpp
    ../src/ui/dialogs/new_canvas_dialog.h
    ../src/ui/dialogs/canvas_size_dialog.cpp
    ../src/ui/dialogs/canvas_size_dialog.h
    ../src/ui/dialogs/shortcut_settings_dialog.cpp
    ../src/ui/dialogs/shortcut_settings_dialog.h
    ../src/ui/dialogs/image_export_dialog.cpp
    ../src/ui/dialogs/image_export_dialog.h
    ../src/ui/canvas/image_canvas.cpp
    ../src/ui/canvas/image_canvas.h
    ../src/ui/tools/brush/brush_tool.cpp
    ../src/ui/tools/brush/brush_tool.h
    ../src/ui/tools/brush/paint_tool.cpp
    ../src/ui/tools/brush/paint_tool.h
    ../src/ui/tools/brush/eraser_tool.cpp
    ../src/ui/tools/brush/eraser_tool.h
    ../src/ui/tools/bucket_fill/bucket_fill_tool.cpp
    ../src/ui/tools/bucket_fill/bucket_fill_tool.h
    ../src/ui/tools/magic_wand/magic_wand_tool.cpp
    ../src/ui/tools/magic_wand/magic_wand_tool.h
    ../src/ui/tools/magic_wand/magic_wand_config.h
    ../src/ui/tools/gradient/linear_gradient_tool.cpp
    ../src/ui/tools/gradient/linear_gradient_tool.h
    ../src/ui/tools/blur/blur_tool.cpp
    ../src/ui/tools/blur/blur_tool.h
    ../src/ui/tools/crop/crop_tool.cpp
    ../src/ui/tools/crop/crop_tool.h
    ../src/ui/tools/eyedropper/eyedropper_tool.cpp
    ../src/ui/tools/eyedropper/eyedropper_tool.h
    ../src/ui/tools/selection/area_selection_tool.cpp
    ../src/ui/tools/selection/area_selection_tool.h
    ../src/ui/tools/lasso/lasso_tool.cpp
    ../src/ui/tools/lasso/lasso_tool.h
    ../src/ui/tools/selection/object/object_selection_tool.cpp
    ../src/ui/tools/selection/object/object_selection_tool.h
    ../src/ui/tools/shapes/shape_tool.cpp
    ../src/ui/tools/shapes/shape_tool.h
    ../src/ui/tools/shapes/shape_palette.cpp
    ../src/ui/tools/shapes/shape_palette.h
    ../src/ui/tools/text/text_tool.cpp
    ../src/ui/tools/text/text_tool.h
    ../src/ui/tools/options/image_tool_options_bar.cpp
    ../src/ui/tools/options/image_tool_options_bar.h
    ../src/ui/tools/tool_sidebar.cpp
    ../src/ui/tools/tool_sidebar.h
    ../src/ui/layers/layer_panel.cpp
    ../src/ui/layers/layer_panel.h
)
target_include_directories(creative-suite-image-editor-export-ui-tests PRIVATE
    ../src/ui/canvas
    ../src/ui/dialogs
    ../src/ui/export
    ../src/ui/import
    ../src/ui/windows
    ../src/ui/tools
    ../src/ui/layers
)
target_link_libraries(creative-suite-image-editor-export-ui-tests PRIVATE
    creative-suite::translations
    creative-suite-image-editor-rendering
    creative-suite::shortcuts
    creative-suite::system-monitor
    Qt6::Widgets
    Qt6::Test
)
target_compile_features(creative-suite-image-editor-export-ui-tests PRIVATE cxx_std_20)
if(MSVC)
    target_compile_options(creative-suite-image-editor-export-ui-tests PRIVATE /W4 /permissive-)
else()
    target_compile_options(creative-suite-image-editor-export-ui-tests PRIVATE -Wall -Wextra -Wpedantic)
endif()
add_creative_suite_test(
    NAME creative-suite-image-editor-export-ui
    COMMAND creative-suite-image-editor-export-ui-tests)
set_tests_properties(creative-suite-image-editor-export-ui PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)

if(WIN32)
    get_target_property(QT_TEST_CORE_DLL Qt6::Core IMPORTED_LOCATION_RELEASE)
    if(NOT QT_TEST_CORE_DLL)
        get_target_property(QT_TEST_CORE_DLL Qt6::Core IMPORTED_LOCATION)
    endif()
    get_filename_component(QT_TEST_BIN_DIR "${QT_TEST_CORE_DLL}" DIRECTORY)
    find_program(QT_TEST_DEPLOY_TOOL windeployqt HINTS "${QT_TEST_BIN_DIR}" REQUIRED)

    foreach(TEST_TARGET IN ITEMS
            creative-suite-image-editor-curves-tests
            creative-suite-image-editor-levels-tests
            creative-suite-image-editor-hue-saturation-tests
            creative-suite-image-editor-exposure-tests
            creative-suite-image-editor-invert-tests
            creative-suite-image-editor-gradient-map-tests
            creative-suite-image-editor-blend-tests
            creative-suite-image-editor-clipping-tests
            creative-suite-image-editor-outline-tests
            creative-suite-image-editor-core-tests
            creative-suite-image-editor-bucket-fill-tests
            creative-suite-image-editor-gradient-tests
            creative-suite-image-editor-blur-tests
            creative-suite-image-editor-mask-tests
            creative-suite-image-editor-raster-tests
            creative-suite-image-editor-format-tests
            creative-suite-image-editor-ui-tests
            creative-suite-image-editor-export-ui-tests)
        add_custom_command(TARGET ${TEST_TARGET} POST_BUILD
            COMMAND "${QT_TEST_DEPLOY_TOOL}"
                --no-translations
                --no-compiler-runtime
                --add-plugin-types imageformats
                --include-plugins qoffscreen
                "$<TARGET_FILE:${TEST_TARGET}>"
            VERBATIM
        )
        creative_suite_deploy_qt_imageformat_plugins(${TEST_TARGET})
    endforeach()
endif()

add_executable(creative-suite-image-editor-interactive-tests image_editor_interactive_test.cpp)
target_link_libraries(creative-suite-image-editor-interactive-tests PRIVATE creative-suite-image-editor-rendering Qt6::Test)
target_compile_features(creative-suite-image-editor-interactive-tests PRIVATE cxx_std_20)
add_creative_suite_test(NAME creative-suite-image-editor-interactive COMMAND creative-suite-image-editor-interactive-tests)
set_tests_properties(creative-suite-image-editor-interactive PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
if(WIN32)
    add_creative_suite_test(NAME creative-suite-image-editor-gpu-raster
        COMMAND creative-suite-image-editor-interactive-tests -o gpu-raster-test.txt,txt)
    set_tests_properties(creative-suite-image-editor-gpu-raster PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=windows" LABELS "native-gpu")
    add_custom_command(TARGET creative-suite-image-editor-interactive-tests POST_BUILD
        COMMAND "${QT_TEST_DEPLOY_TOOL}" --no-translations --no-compiler-runtime --include-plugins qoffscreen "$<TARGET_FILE:creative-suite-image-editor-interactive-tests>" VERBATIM)
endif()

if(WIN32)
    add_creative_suite_test(NAME creative-suite-image-editor-native-rendering-ui
        COMMAND creative-suite-image-editor-ui-tests --rendering-only)
    set_tests_properties(creative-suite-image-editor-native-rendering-ui PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=windows" LABELS "native-gpu")
endif()

if(COMMAND creative_suite_deploy_media_runtime)
    foreach(raster_runtime_target IN ITEMS creative-suite-image-editor-interactive-tests
            creative-suite-image-editor-ui-tests creative-suite-image-editor-export-ui-tests)
        creative_suite_deploy_media_runtime(${raster_runtime_target})
    endforeach()
endif()

add_creative_suite_test(NAME creative-suite-image-editor-outline-ui COMMAND creative-suite-image-editor-ui-tests --outline-only)
set_tests_properties(creative-suite-image-editor-outline-ui PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

add_creative_suite_test(NAME creative-suite-image-editor-clipping-ui COMMAND creative-suite-image-editor-ui-tests --clipping-only)
set_tests_properties(creative-suite-image-editor-clipping-ui PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

add_creative_suite_test(NAME creative-suite-image-editor-blend-ui COMMAND creative-suite-image-editor-ui-tests --blend-only)
set_tests_properties(creative-suite-image-editor-blend-ui PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

add_creative_suite_test(NAME creative-suite-image-editor-gradient-map-ui COMMAND creative-suite-image-editor-ui-tests --gradient-map-only)
set_tests_properties(creative-suite-image-editor-gradient-map-ui PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

add_creative_suite_test(NAME creative-suite-image-editor-brightness-contrast COMMAND creative-suite-image-editor-gradient-map-tests brightnessNumeric brightnessModelPersistence brightnessReference1080p -o -,txt)
set_tests_properties(creative-suite-image-editor-brightness-contrast PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
add_creative_suite_test(NAME creative-suite-image-editor-brightness-contrast-ui COMMAND creative-suite-image-editor-ui-tests --brightness-contrast-only)
set_tests_properties(creative-suite-image-editor-brightness-contrast-ui PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

add_creative_suite_test(NAME creative-suite-image-editor-invert COMMAND creative-suite-image-editor-invert-tests -o -,txt)
set_tests_properties(creative-suite-image-editor-invert PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
add_creative_suite_test(NAME creative-suite-image-editor-exposure-offset-gamma COMMAND creative-suite-image-editor-exposure-tests -o -,txt)
set_tests_properties(creative-suite-image-editor-exposure-offset-gamma PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
add_creative_suite_test(NAME creative-suite-image-editor-exposure-offset-gamma-ui COMMAND creative-suite-image-editor-ui-tests --exposure-offset-gamma-only)
set_tests_properties(creative-suite-image-editor-exposure-offset-gamma-ui PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

add_creative_suite_test(NAME creative-suite-image-editor-hue-saturation COMMAND creative-suite-image-editor-hue-saturation-tests -o -,txt)
set_tests_properties(creative-suite-image-editor-hue-saturation PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
add_creative_suite_test(NAME creative-suite-image-editor-hue-saturation-ui COMMAND creative-suite-image-editor-ui-tests --hue-saturation-only)
set_tests_properties(creative-suite-image-editor-hue-saturation-ui PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

add_creative_suite_test(NAME creative-suite-image-editor-levels COMMAND creative-suite-image-editor-levels-tests -o -,txt)
set_tests_properties(creative-suite-image-editor-levels PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
add_creative_suite_test(NAME creative-suite-image-editor-levels-ui COMMAND creative-suite-image-editor-ui-tests --levels-only)
set_tests_properties(creative-suite-image-editor-levels-ui PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

add_creative_suite_test(NAME creative-suite-image-editor-curves COMMAND creative-suite-image-editor-curves-tests -o -,txt)
set_tests_properties(creative-suite-image-editor-curves PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
add_creative_suite_test(NAME creative-suite-image-editor-curves-ui COMMAND creative-suite-image-editor-ui-tests --curves-only)
set_tests_properties(creative-suite-image-editor-curves-ui PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
