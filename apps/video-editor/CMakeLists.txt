include(GNUInstallDirs)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 CONFIG REQUIRED COMPONENTS Core Widgets OpenGL OpenGLWidgets LinguistTools)
find_package(Qt6 CONFIG QUIET COMPONENTS Multimedia)
creative_suite_find_ffmpeg(AVCODEC AVFORMAT AVUTIL AVFILTER SWRESAMPLE SWSCALE)

if(TARGET Qt6::Multimedia)
    set(CREATIVE_SUITE_HAS_QT_MULTIMEDIA TRUE)
else()
    set(CREATIVE_SUITE_HAS_QT_MULTIMEDIA FALSE)
    message(WARNING "Qt6::Multimedia was not found; audio output will use the diagnostic fallback.")
endif()

add_library(creative-suite-video-audio-filters STATIC src/media/audio_filter_session.cpp)
set_target_properties(creative-suite-video-audio-filters PROPERTIES AUTOMOC OFF)
target_compile_features(creative-suite-video-audio-filters PUBLIC cxx_std_20)
target_include_directories(creative-suite-video-audio-filters PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src ${FFMPEG_INCLUDE_DIRS})
target_link_directories(creative-suite-video-audio-filters PUBLIC ${FFMPEG_LIBRARY_DIRS})
target_link_libraries(creative-suite-video-audio-filters PUBLIC creative-suite::diagnostics ${FFMPEG_LIBRARIES})

add_library(creative-suite-video-voice-isolation STATIC src/media/voice_isolation.cpp resources/voice_isolation.qrc)
set_target_properties(creative-suite-video-voice-isolation PROPERTIES AUTOMOC OFF)
target_compile_features(creative-suite-video-voice-isolation PUBLIC cxx_std_20)
target_include_directories(creative-suite-video-voice-isolation PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src ${FFMPEG_INCLUDE_DIRS})
target_link_libraries(creative-suite-video-voice-isolation PUBLIC creative-suite-video-audio-filters Qt6::Core)

set(MAIN_EDITOR_CORE_SOURCES
    src/media/voice_isolation_render.cpp
    src/application/voice_isolation_coordinator.cpp
    src/application/voice_isolation_coordinator.h
    src/main_window/main_window_audio.cpp
    src/media/audio_ducking_analysis.cpp
    src/main_window/main_window.cpp
    src/main_window/main_window.h
    src/application/composition_interchange.cpp
    src/application/editor_session.cpp
    src/application/editor_session.h
    src/application/media_controller.cpp
    src/application/media_controller.h
    src/application/media_import_service.cpp
    src/application/media_import_service.h
    src/application/project_document_mapper.cpp
    src/application/project_document_mapper.h
    src/application/project_controller.cpp
    src/application/project_controller.h
    src/application/project_open_service.cpp
    src/application/project_open_service.h
    src/application/timeline_command_service.cpp
    src/application/timeline_command_service.h
    src/workspaces/fusion/nodes/model/node_graph.cpp
    src/workspaces/fusion/nodes/model/node_graph.h
    src/workspaces/fusion/nodes/evaluation/node_graph_evaluator.cpp
    src/workspaces/fusion/nodes/evaluation/node_graph_evaluator.h
    src/workspaces/fusion/nodes/ui/node_canvas.cpp
    src/workspaces/fusion/nodes/ui/node_canvas.h
    src/workspaces/color/model/color_graph.cpp
    src/workspaces/color/model/color_graph.h
    src/workspaces/color/evaluation/color_graph_evaluator.cpp
    src/workspaces/color/evaluation/color_graph_evaluator.h
    src/workspaces/color/evaluation/power_window_tracker.cpp
    src/workspaces/color/evaluation/power_window_tracker.h
    src/workspaces/color/ui/color_node_canvas.cpp
    src/workspaces/color/ui/color_node_canvas.h
    src/main_window/main_window_support.cpp
    src/main_window/main_window_support.h
    src/main_window/main_window_interchange.cpp
    src/main_window/main_window_workspace.cpp
    src/main_window/main_window_layouts.cpp
    src/main_window/main_window_effects.cpp
    src/main_window/main_window_project.cpp
    src/main_window/main_window_media.cpp
    src/main_window/main_window_timeline.cpp
    src/main_window/main_window_playback.cpp
    src/main_window/main_window_inspector.cpp
    src/settings/settings_dialog.cpp
    src/settings/settings_dialog.h
    src/settings/shortcut_manager.cpp
    src/settings/shortcut_manager.h
    src/settings/renderer_preferences.cpp
    src/settings/renderer_startup.cpp
    src/rendering/vulkan_preview_surface.cpp
    src/rendering/vulkan_preview_surface.h
    src/settings/user_preferences.cpp
    src/settings/user_preferences.h
    src/system/performance_usage.h
    src/system/system_memory_usage.h
    src/ui/preview/preview_widget.cpp
    src/ui/preview/preview_widget.h
    src/rendering/opengl_preview_surface.cpp
    src/rendering/opengl_preview_surface.h
    src/rendering/frame_compositor.cpp
    src/rendering/frame_compositor.h
    src/rendering/graph_generators.cpp
    src/rendering/graph_generators.h
    src/rendering/adjustment_composition.cpp
    src/rendering/adjustment_composition.h
    src/rendering/offline_export_renderer.cpp
    src/rendering/export_composition.cpp
    src/rendering/export_composition.h
    src/rendering/offline_export_renderer.h
    src/rendering/preview_performance_metrics.cpp
    src/rendering/preview_performance_metrics.h
    src/rendering/text_renderer.cpp
    src/rendering/text_renderer.h
    src/playback/playback_worker.cpp
    src/playback/playback_worker.h
    src/playback/playback_controller.cpp
    src/playback/playback_controller.h
    src/playback/frame_step_navigation.cpp
    src/playback/frame_step_navigation.h
    src/playback/playback_transition_plan.cpp
    src/playback/playback_transition_plan.h
    src/playback/playback_audio_pacing.h
    src/playback/playback_deadline_scheduler.h
    src/playback/playback_frame_mailbox.cpp
    src/playback/playback_frame_mailbox.h
    src/playback/audio_output.cpp
    src/playback/audio_output.h
    src/logging/logger.cpp
    src/logging/logger.h
    src/media/video_decoder.h
    src/media/video_frame.h
    src/media/still_image_decoder.h
    src/media/audio_frame.h
    src/media/audio_playback.cpp
    src/media/audio_playback.h
    src/media/audio_waveform.cpp
    src/media/audio_waveform.h
    src/media/audio_waveform_cache.cpp
    src/media/audio_waveform_cache.h
    src/media/timeline_audio_mix.cpp
    src/media/timeline_audio_mix.h
    src/media/media_library.h
    src/media/video_metadata.h
    src/media/video_playback.cpp
    src/media/video_playback.h
    src/media/video_probe.h
    src/project/project_document.h
    src/project/autosave_manager.cpp
    src/project/autosave_manager.h
    src/project/project_file.cpp
    src/project/project_file.h
    src/project/project_file_detail.h
    src/project/project_file_reader.cpp
    src/project/project_file_writer.cpp
    src/project/project_document_validator.cpp
    src/timeline/timeline_model.cpp
    src/timeline/timeline_model.h
    src/timeline/timeline_frame_rate.h
    src/timeline/timeline_time.h
    src/timeline/timeline_clip_edge_command.cpp
    src/timeline/timeline_clip_edge_command.h
    src/timeline/timeline_layout.h
    src/timeline/timeline_geometry.cpp
    src/timeline/timeline_geometry.h
    src/timeline/timeline_drop_validation.cpp
    src/timeline/timeline_drop_validation.h
    src/timeline/timeline_interaction_painter.cpp
    src/timeline/timeline_interaction_painter.h
    src/timeline/timeline_interaction_controller.cpp
    src/timeline/timeline_interaction_controller.h
    src/timeline/timeline_zoom.h
    src/timeline/timeline_transform.cpp
    src/timeline/timeline_transform.h
    src/timeline/timeline_history.cpp
    src/timeline/timeline_history.h
    src/timeline/timeline_track_header_overlay.cpp
    src/timeline/timeline_track_header_overlay.h
    src/timeline/timeline_trim_gesture.cpp
    src/timeline/timeline_trim_gesture.h
    src/timeline/timeline_widget.cpp
    src/timeline/timeline_widget.h
    src/ui/media_browser/media_browser_list_widget.cpp
    src/ui/media_browser/media_browser_list_widget.h
    src/ui/media_browser/media_browser_bin_tree_widget.cpp
    src/ui/media_browser/media_browser_bin_tree_widget.h
    src/ui/media_browser/media_drag_mime.h
    src/ui/effects/effects_catalog.cpp
    src/ui/effects/effects_catalog.h
    src/ui/effects/effects_favorites_widget.cpp
    src/ui/effects/effects_favorites_widget.h
    src/ui/effects/effects_toolbox_widget.cpp
    src/ui/effects/effects_toolbox_widget.h
    src/ui/effects/effects_list_widget.cpp
    src/ui/effects/effects_list_widget.h
    src/ui/inspector/inspector_double_spin_box.cpp
    src/ui/inspector/inspector_double_spin_box.h
    src/ui/inspector/keyframe_icon.cpp
    src/ui/inspector/keyframe_icon.h
    src/ui/functions/function_palette.cpp
    src/ui/functions/function_palette.h
    src/ui/functions/function_palette_item_delegate.cpp
    src/ui/functions/function_palette_item_delegate.h
    src/ui/system/system_memory_details_dialog.cpp
    src/ui/system/system_memory_details_dialog.h
    src/ui/system/system_memory_indicator.cpp
    src/ui/system/system_memory_indicator.h
    src/ui/timeline/timeline_end_buttons.cpp
    src/ui/timeline/timeline_end_buttons.h
    src/ui/workspace/workspace_host.cpp
    src/ui/workspace/workspace_host.h
    src/ui/workspace/workspace_page_id.h
    src/ui/workspace/workspace_page_transition.cpp
    src/ui/workspace/workspace_page_transition.h
    src/ui/workspace/workspace_transition_controller.cpp
    src/ui/workspace/workspace_transition_controller.h
    src/workspaces/edit/ui/edit_workspace.cpp
    src/workspaces/edit/ui/edit_workspace.h
    src/workspaces/edit/commands/edit_workspace_actions.cpp
    src/workspaces/edit/commands/edit_workspace_actions.h
    src/workspaces/edit/ui/edit_workspace_ui.h
    src/workspaces/edit/controllers/edit_workspace_background.cpp
    src/workspaces/edit/controllers/edit_workspace_controller.cpp
    src/workspaces/edit/controllers/edit_workspace_controller.h
    src/workspaces/audio/ui/audio_workspace.cpp
    src/workspaces/audio/ui/audio_effect_chain_dialog.h
    src/workspaces/color/ui/camera_raw_page.cpp
    src/workspaces/color/ui/camera_raw_page.h
    src/workspaces/color/ui/color_match_page.cpp
    src/workspaces/color/ui/color_match_page.h
    src/workspaces/color/ui/primaries_bars_page.cpp
    src/workspaces/color/ui/primaries_bars_page.h
    src/workspaces/color/ui/hdr_wheels_page.cpp
    src/workspaces/color/ui/hdr_wheels_page.h
    src/workspaces/color/ui/rgb_mixer_page.cpp
    src/workspaces/color/ui/rgb_mixer_page.h
    src/workspaces/color/ui/motion_effects_page.cpp
    src/workspaces/color/ui/motion_effects_page.h
    src/workspaces/color/ui/curves_page.cpp
    src/workspaces/color/ui/curves_page.h
    src/workspaces/color/ui/color_slice_page.cpp
    src/workspaces/color/ui/color_slice_page.h
    src/workspaces/color/ui/chroma_warp_page.cpp
    src/workspaces/color/ui/chroma_warp_page.h
    src/workspaces/color/ui/qualifier_page.cpp
    src/workspaces/color/ui/qualifier_page.h
    src/workspaces/color/ui/window_page.cpp
    src/workspaces/color/ui/window_page.h
    src/workspaces/color/ui/tracker_page.cpp
    src/workspaces/color/ui/tracker_page.h
    src/workspaces/color/ui/smart_mask_page.cpp
    src/workspaces/color/ui/smart_mask_page.h
    src/workspaces/color/ui/blur_page.cpp
    src/workspaces/color/ui/blur_page.h
    src/workspaces/color/ui/key_page.cpp
    src/workspaces/color/ui/key_page.h
    src/workspaces/color/ui/input_sizing_page.cpp
    src/workspaces/color/ui/input_sizing_page.h
    src/workspaces/color/ui/keyframes_page.cpp
    src/workspaces/color/ui/keyframes_page.h
    src/workspaces/color/ui/scopes_page.cpp
    src/workspaces/color/ui/scopes_page.h
    src/workspaces/color/ui/info_page.cpp
    src/workspaces/color/ui/info_page.h
    src/workspaces/color/ui/color_timeline_view.cpp
    src/workspaces/color/ui/color_timeline_view.h
    src/workspaces/color/ui/color_tool_icons.cpp
    src/workspaces/color/ui/color_tool_icons.h
    src/workspaces/color/ui/color_workspace.cpp
    src/workspaces/color/ui/color_workspace.h
    src/workspaces/audio/ui/audio_workspace.h
    src/workspaces/fusion/ui/fusion_workspace.cpp
    src/workspaces/fusion/ui/fusion_workspace.h
    src/workspaces/render/ui/render_workspace.cpp
    src/workspaces/render/ui/render_workspace.h
    src/rendering/render_job.h
    src/rendering/render_output_capabilities.cpp
    src/rendering/render_output_capabilities.h
    src/workspaces/render/queue/render_queue_model.cpp
    src/workspaces/render/queue/render_queue_model.h
    src/workspaces/render/queue/render_queue_controller.cpp
    src/workspaces/render/queue/render_queue_controller.h
)

add_library(creative-suite-main-editor-core STATIC
    ${MAIN_EDITOR_CORE_SOURCES}
)

add_executable(creative-suite-main-editor
    src/main.cpp
    src/update_ui/update_center.cpp
    src/update_ui/update_center.h
    src/update_ui/update_dialog.cpp
    src/update_ui/update_dialog.h
    resources/app_icon.qrc
    resources/translations.qrc
)

target_link_libraries(creative-suite-main-editor PRIVATE
    creative-suite-main-editor-core
    creative-suite::translations
)
target_link_libraries(creative-suite-main-editor PRIVATE creative-suite::updater)
target_compile_definitions(creative-suite-main-editor PRIVATE
    CREATIVE_SUITE_APP_VERSION="${CREATIVE_SUITE_VERSION_VIDEO_EDITOR}")

set(VIDEO_EDITOR_TRANSLATION_TS "${CMAKE_SOURCE_DIR}/languages/video-editor/pt_BR.ts")
set(VIDEO_EDITOR_TRANSLATION_QM "${CMAKE_SOURCE_DIR}/languages/video-editor/pt_BR.qm")
set(VIDEO_EDITOR_GENERATED_TRANSLATION_QM
    "${CMAKE_CURRENT_BINARY_DIR}/translations/video-editor/pt_BR.qm")
add_custom_command(
    OUTPUT "${VIDEO_EDITOR_GENERATED_TRANSLATION_QM}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory
            "${CMAKE_CURRENT_BINARY_DIR}/translations/video-editor"
    COMMAND "$<TARGET_FILE:Qt6::lrelease>" "${VIDEO_EDITOR_TRANSLATION_TS}"
            -qm "${VIDEO_EDITOR_GENERATED_TRANSLATION_QM}"
    DEPENDS "${VIDEO_EDITOR_TRANSLATION_TS}"
    VERBATIM
)
add_custom_target(creative-suite-video-editor-translation-catalog
    COMMAND "${CMAKE_COMMAND}" -E compare_files
            "${VIDEO_EDITOR_GENERATED_TRANSLATION_QM}"
            "${VIDEO_EDITOR_TRANSLATION_QM}"
    DEPENDS "${VIDEO_EDITOR_GENERATED_TRANSLATION_QM}"
            "${VIDEO_EDITOR_TRANSLATION_QM}"
    COMMENT "Checking that the tracked Video Editor catalog matches its TS source"
    VERBATIM
)
add_dependencies(creative-suite-main-editor creative-suite-video-editor-translation-catalog)

add_custom_target(update-video-editor-translations
    COMMAND "$<TARGET_FILE:Qt6::lupdate>" -no-obsolete -target-language pt_BR
            ${MAIN_EDITOR_CORE_SOURCES}
            -ts "${VIDEO_EDITOR_TRANSLATION_TS}"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    COMMENT "Updating the Video Editor translation source"
    VERBATIM
)

target_link_libraries(creative-suite-main-editor-core PUBLIC
    creative-suite-video-voice-isolation
    creative-suite-video-audio-filters
    creative-suite::composition-exchange
    creative-suite::motion-handoff
    creative-suite::translations
    creative-suite::app-locator
    Qt6::Widgets
    Qt6::OpenGL
    Qt6::OpenGLWidgets
    ${FFMPEG_LIBRARIES}
    creative-suite::animation
    creative-suite::composition
    creative-suite::composition-opengl
    creative-suite::effects
    creative-suite::diagnostics
    creative-suite::media-frame
    creative-suite::video-media
    creative-suite::video-encoding
    creative-suite::media-assets
    creative-suite::shortcuts
    creative-suite::system-monitor
)

if(WIN32)
    target_link_libraries(creative-suite-main-editor-core PUBLIC Psapi)
endif()

if(CREATIVE_SUITE_HAS_QT_MULTIMEDIA)
    target_link_libraries(creative-suite-main-editor-core PUBLIC Qt6::Multimedia)
    target_compile_definitions(creative-suite-main-editor-core PUBLIC CREATIVE_SUITE_HAS_QT_MULTIMEDIA=1)
endif()

target_include_directories(creative-suite-main-editor-core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${FFMPEG_INCLUDE_DIRS}
)

target_link_directories(creative-suite-main-editor-core PUBLIC
    ${FFMPEG_LIBRARY_DIRS}
)

target_compile_features(creative-suite-main-editor-core PUBLIC cxx_std_20)
target_compile_features(creative-suite-main-editor PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(creative-suite-main-editor-core PRIVATE /W4 /permissive-)
    target_compile_options(creative-suite-main-editor PRIVATE /W4 /permissive-)
else()
    target_compile_options(creative-suite-main-editor-core PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(creative-suite-main-editor PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

set_target_properties(creative-suite-main-editor PROPERTIES
    OUTPUT_NAME creative-suite-video-editor
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)

if(WIN32)
    set(APP_ICON_FILE "${CMAKE_SOURCE_DIR}/docs/assets/app-icons/video-editor.ico")
    set(APP_PRODUCT_NAME "Video Editor")
    set(APP_INTERNAL_ID "video-editor")
    set(APP_EXECUTABLE_NAME "creative-suite-video-editor.exe")
    set(APP_VERSION_STRING "${CREATIVE_SUITE_VERSION_VIDEO_EDITOR}")
    string(REPLACE "." "," APP_FILE_VERSION "${APP_VERSION_STRING}.0")
    configure_file(
        "${CMAKE_SOURCE_DIR}/cmake/windows_app_icon.rc.in"
        "${CMAKE_CURRENT_BINARY_DIR}/video_editor_app_icon.rc"
        @ONLY
    )
    target_sources(creative-suite-main-editor PRIVATE
        "${CMAKE_CURRENT_BINARY_DIR}/video_editor_app_icon.rc"
    )
endif()

install(TARGETS creative-suite-main-editor COMPONENT video-editor
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_generate_deploy_app_script(
    TARGET creative-suite-main-editor
    OUTPUT_SCRIPT deploy_script
    NO_TRANSLATIONS
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script} COMPONENT video-editor)

# Make the Release executable directly runnable from the CMake build tree on
# Windows. The Qt location is discovered from the imported Qt target; no local
# developer path is stored in the project.
if(WIN32)
    get_target_property(QT_CORE_DLL Qt6::Core IMPORTED_LOCATION_RELEASE)
    if(NOT QT_CORE_DLL)
        get_target_property(QT_CORE_DLL Qt6::Core IMPORTED_LOCATION)
    endif()
    get_filename_component(QT_BIN_DIR "${QT_CORE_DLL}" DIRECTORY)
    find_program(QT_DEPLOY_TOOL windeployqt HINTS "${QT_BIN_DIR}" REQUIRED)

    set(MAIN_EDITOR_POST_BUILD_COMMANDS
        COMMAND "${QT_DEPLOY_TOOL}"
            --no-translations
            --no-compiler-runtime
            "$<TARGET_FILE:creative-suite-main-editor>"
    )

    set(FFMPEG_RUNTIME_DLLS)
    foreach(FFMPEG_LIBRARY_DIR IN LISTS FFMPEG_LIBRARY_DIRS)
        if(FFMPEG_LIBRARY_DIR MATCHES "[/\\\\]debug([/\\\\]|$)")
            continue()
        endif()
        get_filename_component(FFMPEG_ROOT_DIR "${FFMPEG_LIBRARY_DIR}" DIRECTORY)
        foreach(FFMPEG_RUNTIME_NAME IN ITEMS avcodec avdevice avfilter avformat avutil swresample swscale)
            file(GLOB FFMPEG_RUNTIME_MATCHES
                "${FFMPEG_ROOT_DIR}/bin/${FFMPEG_RUNTIME_NAME}-*.dll")
            list(APPEND FFMPEG_RUNTIME_DLLS ${FFMPEG_RUNTIME_MATCHES})
        endforeach()
    endforeach()
    list(REMOVE_DUPLICATES FFMPEG_RUNTIME_DLLS)

    if(FFMPEG_RUNTIME_DLLS)
        install(FILES ${FFMPEG_RUNTIME_DLLS} COMPONENT video-editor
            DESTINATION ${CMAKE_INSTALL_BINDIR}
        )

        list(APPEND MAIN_EDITOR_POST_BUILD_COMMANDS
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                ${FFMPEG_RUNTIME_DLLS}
                "$<TARGET_FILE_DIR:creative-suite-main-editor>"
        )
    endif()

    add_custom_command(TARGET creative-suite-main-editor POST_BUILD
        ${MAIN_EDITOR_POST_BUILD_COMMANDS}
        VERBATIM
    )
endif()

add_custom_command(TARGET creative-suite-main-editor POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:creative-suite-main-editor>/licenses/rnnoise-std-v1"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/resources/audio-models/rnnoise-std-v1/COPYING" "${CMAKE_CURRENT_SOURCE_DIR}/resources/audio-models/rnnoise-std-v1/README.md" "$<TARGET_FILE_DIR:creative-suite-main-editor>/licenses/rnnoise-std-v1"
    VERBATIM)
install(FILES resources/audio-models/rnnoise-std-v1/COPYING resources/audio-models/rnnoise-std-v1/README.md
    DESTINATION ${CMAKE_INSTALL_DATADIR}/creative-suite/video-editor/licenses/rnnoise-std-v1)
