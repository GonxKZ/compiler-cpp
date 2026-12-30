# Runs a command in its own empty folder, for cpp20_add_test().
#
#   cmake -D FOLDER=<path> -D EXIT_CODE=<number> -D LABEL=<label>
#         -P RunInFolder.cmake -- <command>...

cmake_minimum_required(VERSION 3.25)

set(command "")
set(index 0)
set(found_separator OFF)
while(index LESS CMAKE_ARGC)
    if(found_separator)
        list(APPEND command "${CMAKE_ARGV${index}}")
    elseif(CMAKE_ARGV${index} STREQUAL "--")
        set(found_separator ON)
    endif()
    math(EXPR index "${index} + 1")
endwhile()

if(LABEL STREQUAL "fuzz")
    set(seconds 5)
    if(DEFINED ENV{FUZZ_SECONDS})
        set(seconds "$ENV{FUZZ_SECONDS}")
    endif()
    list(APPEND command "-max_total_time=${seconds}")
endif()

file(REMOVE_RECURSE "${FOLDER}")
file(MAKE_DIRECTORY "${FOLDER}")
execute_process(COMMAND ${command} WORKING_DIRECTORY "${FOLDER}" RESULT_VARIABLE result)
if(NOT result STREQUAL EXIT_CODE)
    # What it has written stays, to find out why.
    message(FATAL_ERROR "Expected exit code ${EXIT_CODE}, got: ${result}, in ${FOLDER}")
endif()
file(REMOVE_RECURSE "${FOLDER}")
