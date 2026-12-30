# Test support.add-test. Checks what cpp20_find_tool() and cpp20_add_test() do in a
# small project, because in this one every tool is there and nothing fails.
#
# MODULES: the folder cmake/ of the repository.

cmake_minimum_required(VERSION 3.25)

# What a previous run has left.
file(REMOVE_RECURSE sample optional required misspelled failing)

# One folder looks for the tools and another one uses them, as two modules can do.
file(WRITE sample/tools/CMakeLists.txt [=[
cpp20_find_tool(PRESENT nobody-has-this-tool cmake)
cpp20_find_tool(ABSENT nobody-has-this-tool nor-this-one)
find_program(NEVER_REQUIRED nobody-has-this-tool)
]=])
file(WRITE sample/CMakeLists.txt [=[
cmake_minimum_required(VERSION 3.25)
project(sample LANGUAGES NONE)
enable_testing()
list(APPEND CMAKE_MODULE_PATH "${MODULES}")
include(Tests)

add_subdirectory(tools)
cpp20_add_test(sample NAME present COMMAND "${PRESENT}" --version TOOLS PRESENT)
cpp20_add_test(sample NAME absent COMMAND "${ABSENT}" --version TOOLS PRESENT ABSENT)
cpp20_add_test(sample NAME never-required COMMAND "${NEVER_REQUIRED}" TOOLS NEVER_REQUIRED)
cpp20_add_test(sample NAME fuzzer COMMAND "${PRESENT}" -E echo LABEL fuzz)
if(MISSPELLED)
    cpp20_add_test(sample NAME misspelled COMMAND "${PRESENT}" --version TOOLS PRESNT)
endif()
if(FAILING)
    cpp20_add_test(sample NAME failing COMMAND "${PRESENT}" -E touch evidence.txt EXIT_CODE 1)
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
set(list_tests "${CMAKE_CTEST_COMMAND}" --test-dir optional --show-only)
set(run_tests "${CMAKE_CTEST_COMMAND}" --test-dir optional --verbose)

# Without a tool, its test is skipped and says which one is missing.
check(success COMMAND ${configure} -B optional OUTPUT "Not found: nobody-has-this-tool")
check(success COMMAND ${run_tests} OUTPUT
    "sample.present \\.+ +Passed"
    "Skipped: nobody-has-this-tool or nor-this-one is missing"
    "sample.absent \\.+\\*\\*\\*Skipped"
    "Skipped: NEVER_REQUIRED is missing")

# What a test has written goes away when it passes.
if(EXISTS "${CMAKE_CURRENT_BINARY_DIR}/optional/present")
    message(SEND_ERROR "The folder of a test that passes is still there")
endif()

# Every test has its label, also when it is skipped. The CI looks for the fuzz tests by
# theirs: if it were lost, none would run and nobody would notice.
check(success COMMAND ${list_tests} --label-regex "^unit$"
    OUTPUT "sample.present" "sample.absent" "sample.never-required" "Total Tests: 3")
check(success COMMAND ${list_tests} --label-regex "^fuzz$"
    OUTPUT "sample.fuzzer" "Total Tests: 1")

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

# And a limit of its own: the one of the presets, a minute, is what each one lasts in the CI.
check(success COMMAND ${list_tests}=json-v1 OUTPUT "\"TIMEOUT\",[ \n]*\"value\" : 1200")

# What a failing test has written stays, such as the input that a fuzz test finds. What was
# there before it does not.
check(success COMMAND ${configure} -B failing -D FAILING=ON)
file(WRITE failing/failing/old.txt "")
check(failure COMMAND "${CMAKE_CTEST_COMMAND}" --test-dir failing --output-on-failure
    OUTPUT "Expected exit code 1, got: 0")
if(NOT EXISTS "${CMAKE_CURRENT_BINARY_DIR}/failing/failing/evidence.txt")
    message(SEND_ERROR "The folder of the failing test is gone")
endif()
if(EXISTS "${CMAKE_CURRENT_BINARY_DIR}/failing/failing/old.txt")
    message(SEND_ERROR "The test has not started in an empty folder")
endif()
