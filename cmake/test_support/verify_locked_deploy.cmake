# Checks that run_locked_deploy.cmake forwards arguments to the tool, succeeds
# when the tool succeeds and fails when it keeps failing.
#
# Run with: cmake -DSOURCE_DIR=<repository> -DWORK_DIR=<scratch> -P <this file>
foreach(required IN ITEMS SOURCE_DIR WORK_DIR)
    if(NOT DEFINED ${required})
        message(FATAL_ERROR "${required} is required.")
    endif()
endforeach()

file(REMOVE_RECURSE "${WORK_DIR}")
file(MAKE_DIRECTORY "${WORK_DIR}")
file(WRITE "${WORK_DIR}/source.txt" "deployed")
set(script "${SOURCE_DIR}/cmake/run_locked_deploy.cmake")

# The "tool" copies a file; its last argument plays the role of the target file.
execute_process(
    COMMAND "${CMAKE_COMMAND}" -P "${script}" --
        "${CMAKE_COMMAND}" -E copy "${WORK_DIR}/source.txt" "${WORK_DIR}/target.txt"
    RESULT_VARIABLE result)
if(NOT result EQUAL 0 OR NOT EXISTS "${WORK_DIR}/target.txt")
    message(FATAL_ERROR "A successful deployment command was not run correctly.")
endif()

execute_process(
    COMMAND "${CMAKE_COMMAND}" -P "${script}" --
        "${CMAKE_COMMAND}" -E false "${WORK_DIR}/target.txt"
    RESULT_VARIABLE result
    OUTPUT_QUIET
    ERROR_QUIET)
if(result EQUAL 0)
    message(FATAL_ERROR "A failing deployment command was reported as successful.")
endif()
