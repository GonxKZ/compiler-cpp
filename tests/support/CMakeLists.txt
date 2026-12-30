add_library(cpp20-compiler-test-main STATIC main.cpp)
target_link_libraries(cpp20-compiler-test-main PUBLIC GTest::gmock)
cpp20_enable_warnings(cpp20-compiler-test-main)
cpp20_register_sources(main.cpp)

# One tool that exists and one that does not. The second call is not cpp20_find_tool()
# because the CI would stop there.
cpp20_find_tool(SOME_TOOL cmake)
find_program(MISSING_TOOL nobody-has-this-tool)
cpp20_add_test(support
    SOURCES test_main.cpp
    TOOLS SOME_TOOL MISSING_TOOL
)

# Not with cpp20_add_test(), because it is what this one checks: if it took a failure for a
# success, it would do the same with this test.
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/add-test")
add_test(NAME support.add-test
    COMMAND "${CMAKE_COMMAND}" -D "MODULES=${PROJECT_SOURCE_DIR}/cmake"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/test_add_test.cmake"
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/add-test")
set_tests_properties(support.add-test PROPERTIES LABELS unit)
