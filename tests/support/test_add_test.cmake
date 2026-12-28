# Test support.add-test. Checks what cpp20_find_tool() and cpp20_add_test() do in a
# small project, because in this one every tool is there and nothing fails.
#
# MODULES: the folder cmake/ of the repository.

cmake_minimum_required(VERSION 3.25)

file(WRITE sample/CMakeLists.txt [=[
cmake_minimum_required(VERSION 3.25)
project(sample LANGUAGES NONE)
enable_testing()
list(APPEND CMAKE_MODULE_PATH "${MODULES}")
include(Tests)

cpp20_find_tool(PRESENT cmake)
cpp20_find_tool(ABSENT nobody-has-this-tool nor-this-one)
cpp20_add_test(sample NAME present COMMAND "${PRESENT}" --version TOOLS PRESENT)
cpp20_add_test(sample NAME absent COMMAND "${ABSENT}" --version TOOLS PRESENT ABSENT)
cpp20_add_test(sample NAME fuzzer COMMAND "${PRESENT}" -E echo LABEL fuzz)
if(MISSPELLED)
    cpp20_add_test(sample NAME misspelled COMMAND "${PRESENT}" --version TOOLS PRESNT)
endif()
]=])

# check(<success|failure> COMMAND <command>... OUTPUT <regular expression>...)
function(check expected)
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "" "COMMAND;OUTPUT")
    execute_process(COMMAND ${arg_COMMAND}
        RESULT_VARIABLE result OUTPUT_VARIABLE output ERROR_VARIABLE output)
    set(actual failure)
    if(result EQUAL 0)
        set(actual success)
    endif()

    list(JOIN arg_COMMAND " " command)
    if(NOT actual STREQUAL expected)
        message(SEND_ERROR "Expected ${expected}, got ${actual}: ${command}\n${output}")
    endif()
    foreach(regex IN LISTS arg_OUTPUT)
        if(NOT output MATCHES "${regex}")
            message(SEND_ERROR "Nothing matches \"${regex}\": ${command}\n${output}")
        endif()
    endforeach()
endfunction()

set(configure "${CMAKE_COMMAND}" -S sample -G Ninja -D "MODULES=${MODULES}")
set(run_tests "${CMAKE_CTEST_COMMAND}" --test-dir optional --verbose)

# Without a tool, its test is skipped and says which one is missing.
check(success COMMAND ${configure} -B optional OUTPUT "Not found: nobody-has-this-tool")
check(success COMMAND ${run_tests} OUTPUT
    "sample.present \\.+ +Passed"
    "Skipped: nobody-has-this-tool"
    "sample.absent \\.+\\*\\*\\*Skipped")

# If every tool is required, the configuration stops.
check(failure COMMAND ${configure} -B required -D CPP20_COMPILER_REQUIRE_TOOLS=ON
    OUTPUT "Not found: nobody-has-this-tool" "CPP20_COMPILER_REQUIRE_TOOLS")

# A tool that nobody has looked for is a mistake, not a reason to skip the test.
check(failure COMMAND ${configure} -B misspelled -D MISSPELLED=ON OUTPUT "PRESNT")

# A fuzz test gets the seconds that it has to last.
unset(ENV{FUZZ_SECONDS})
check(success COMMAND ${run_tests} OUTPUT "-max_total_time=5\n")
set(ENV{FUZZ_SECONDS} 60)
check(success COMMAND ${run_tests} OUTPUT "-max_total_time=60\n")
