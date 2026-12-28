include(GoogleTest)

# cpp20_add_test(<module> SOURCES <file>... [DEPENDS <module>...])
#
# Builds the GoogleTest program of a module. CTest gets one test for each case,
# called <module>.<suite>.<case>. The program's main() is tests/support/main.cpp,
# which runs each case in its own empty folder.
#
# cpp20_add_test(<module> NAME <name> COMMAND <command>...
#                [EXIT_CODE <number>] [LABEL <label>])
#
# Adds the test <module>.<name>, which runs a command in its own empty folder and
# expects that exit code, 0 by default. <command> can start with a target.
#
# Labels: unit (the default), programs, errors, reference and fuzz.
function(cpp20_add_test module)
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "NAME;EXIT_CODE;LABEL" "SOURCES;DEPENDS;COMMAND")

    if(arg_SOURCES)
        set(target cpp20-compiler-${module}-tests)
        add_executable(${target} ${arg_SOURCES})
        list(TRANSFORM arg_DEPENDS PREPEND "cpp20-compiler::")
        target_link_libraries(${target} PRIVATE cpp20-compiler-test-main ${arg_DEPENDS})
        cpp20_enable_warnings(${target})
        cpp20_register_sources(${arg_SOURCES})
        # The default limit to list the cases is 5 seconds, too short for a
        # sanitized program on a busy machine.
        gtest_discover_tests(${target} TEST_PREFIX "${module}." DISCOVERY_TIMEOUT 60
            PROPERTIES LABELS unit)
        return()
    endif()

    if(NOT DEFINED arg_EXIT_CODE)
        set(arg_EXIT_CODE 0)
    endif()
    if(NOT DEFINED arg_LABEL)
        set(arg_LABEL unit)
    endif()
    list(POP_FRONT arg_COMMAND program)
    if(TARGET ${program})
        set(program "$<TARGET_FILE:${program}>")
    endif()
    add_test(NAME ${module}.${arg_NAME}
        COMMAND "${CMAKE_COMMAND}"
            -D "FOLDER=${CMAKE_CURRENT_BINARY_DIR}/${arg_NAME}"
            -D "EXIT_CODE=${arg_EXIT_CODE}"
            -P "${PROJECT_SOURCE_DIR}/cmake/RunInFolder.cmake" -- "${program}" ${arg_COMMAND})
    set_tests_properties(${module}.${arg_NAME} PROPERTIES LABELS ${arg_LABEL})
endfunction()
