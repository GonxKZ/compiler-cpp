include(GoogleTest)
include(Tools)

# cpp20_add_test(<module> SOURCES <file>... [DEPENDS <module>...] [TOOLS <variable>...])
#
# Builds the GoogleTest program of a module. CTest gets one test for each case,
# called <module>.<suite>.<case>. The program's main() is tests/support/main.cpp,
# which runs each case in its own empty folder.
#
# cpp20_add_test(<module> NAME <name> COMMAND <command>...
#                [EXIT_CODE <number>] [LABEL <label>] [TOOLS <variable>...])
#
# Adds the test <module>.<name>, which runs a command in its own empty folder and
# expects that exit code, 0 by default. <command> can start with a target.
#
# TOOLS lists the variables of cpp20_find_tool() that the test needs. A command is
# skipped if one of the tools is missing. A GoogleTest program gets each path in a
# macro with the name of the variable, and an empty one if the tool is missing: the
# cases that need it have to call GTEST_SKIP().
#
# Labels: unit (the default), programs, errors, reference and fuzz. A command with
# the label fuzz is a libFuzzer program, which never ends on its own: it gets
# -max_total_time with the seconds of the environment variable FUZZ_SECONDS, or 5.
function(cpp20_add_test module)
    cmake_parse_arguments(PARSE_ARGV 1 arg
        "" "NAME;EXIT_CODE;LABEL" "SOURCES;DEPENDS;COMMAND;TOOLS")

    foreach(tool IN LISTS arg_TOOLS)
        if(NOT DEFINED ${tool})
            message(FATAL_ERROR "${tool} is not a variable of cpp20_find_tool()")
        endif()
    endforeach()

    if(arg_SOURCES)
        set(target cpp20-compiler-${module}-tests)
        add_executable(${target} ${arg_SOURCES})
        list(TRANSFORM arg_DEPENDS PREPEND "cpp20-compiler::")
        target_link_libraries(${target} PRIVATE cpp20-compiler-test-main ${arg_DEPENDS})
        foreach(tool IN LISTS arg_TOOLS)
            set(path "")
            if(${tool})
                set(path "${${tool}}")
            endif()
            target_compile_definitions(${target} PRIVATE "${tool}=\"${path}\"")
        endforeach()
        cpp20_enable_warnings(${target})
        cpp20_register_sources(${arg_SOURCES})
        # The default limit to list the cases is 5 seconds, too short for a
        # sanitized program on a busy machine.
        gtest_discover_tests(${target} TEST_PREFIX "${module}." DISCOVERY_TIMEOUT 60
            PROPERTIES LABELS unit)
        return()
    endif()

    set(test ${module}.${arg_NAME})
    if(NOT DEFINED arg_EXIT_CODE)
        set(arg_EXIT_CODE 0)
    endif()
    if(NOT DEFINED arg_LABEL)
        set(arg_LABEL unit)
    endif()

    foreach(tool IN LISTS arg_TOOLS)
        if(NOT ${tool})
            add_test(NAME ${test}
                COMMAND "${CMAKE_COMMAND}" -E echo "Skipped: ${${tool}_NAMES} is missing")
            set_tests_properties(${test} PROPERTIES
                LABELS ${arg_LABEL} SKIP_REGULAR_EXPRESSION "^Skipped: ")
            return()
        endif()
    endforeach()

    list(POP_FRONT arg_COMMAND program)
    if(TARGET ${program})
        set(program "$<TARGET_FILE:${program}>")
    endif()
    add_test(NAME ${test}
        COMMAND "${CMAKE_COMMAND}"
            -D "FOLDER=${CMAKE_CURRENT_BINARY_DIR}/${arg_NAME}"
            -D "EXIT_CODE=${arg_EXIT_CODE}"
            -D "LABEL=${arg_LABEL}"
            -P "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/RunInFolder.cmake" -- "${program}" ${arg_COMMAND})
    set_tests_properties(${test} PROPERTIES LABELS ${arg_LABEL})
    if(arg_LABEL STREQUAL "fuzz")
        # The limit of the presets, one minute, is for tests that end on their own.
        set_tests_properties(${test} PROPERTIES TIMEOUT 1200)
    endif()
endfunction()
