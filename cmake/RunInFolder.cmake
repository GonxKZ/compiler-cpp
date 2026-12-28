# Runs a command in its own empty folder, for cpp20_add_test().
#
#   cmake -D FOLDER=<path> -D EXIT_CODE=<number> -P RunInFolder.cmake -- <command>...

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

file(REMOVE_RECURSE "${FOLDER}")
file(MAKE_DIRECTORY "${FOLDER}")
execute_process(COMMAND ${command} WORKING_DIRECTORY "${FOLDER}" RESULT_VARIABLE result)
file(REMOVE_RECURSE "${FOLDER}")

if(NOT result STREQUAL EXIT_CODE)
    message(FATAL_ERROR "Expected exit code ${EXIT_CODE}, got: ${result}")
endif()
