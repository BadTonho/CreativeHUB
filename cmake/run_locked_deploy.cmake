# Runs a deployment tool while holding a lock on the target's output directory.
#
# Several test executables share one output directory, and parallel builds can
# otherwise run windeployqt on it at the same time. A failed run is retried
# because other build steps may still be writing there.
#
# Usage: cmake -P run_locked_deploy.cmake -- <tool> [arguments...] <target file>
set(command)
set(after_separator FALSE)
math(EXPR last_index "${CMAKE_ARGC} - 1")
foreach(index RANGE ${last_index})
    if(after_separator)
        list(APPEND command "${CMAKE_ARGV${index}}")
    elseif(CMAKE_ARGV${index} STREQUAL "--")
        set(after_separator TRUE)
    endif()
endforeach()
if(NOT command)
    message(FATAL_ERROR "No deployment command was given after '--'.")
endif()

set(target_file "${CMAKE_ARGV${last_index}}")
get_filename_component(target_dir "${target_file}" DIRECTORY)
if(target_dir STREQUAL "")
    set(target_dir ".")
endif()
file(LOCK "${target_dir}/.deploy.lock" GUARD PROCESS TIMEOUT 900)

set(attempts 3)
foreach(attempt RANGE 1 ${attempts})
    execute_process(COMMAND ${command} RESULT_VARIABLE result)
    if(result STREQUAL "0")
        return()
    endif()
    message(STATUS "Deployment attempt ${attempt}/${attempts} failed: ${result}")
    if(attempt LESS attempts)
        execute_process(COMMAND "${CMAKE_COMMAND}" -E sleep 5)
    endif()
endforeach()
message(FATAL_ERROR "Deployment failed after ${attempts} attempts: ${target_file}")
