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
cpp20_add_test(support
    NAME add-test
    COMMAND "${CMAKE_COMMAND}" -D "MODULES=${PROJECT_SOURCE_DIR}/cmake"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/test_add_test.cmake"
)

cpp20_register_sources(fuzz_sample.cpp)
if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    add_executable(sample-fuzzer fuzz_sample.cpp)
    target_compile_options(sample-fuzzer PRIVATE -fsanitize=fuzzer)
    target_link_options(sample-fuzzer PRIVATE -fsanitize=fuzzer)
    cpp20_add_test(support NAME fuzz-sample COMMAND sample-fuzzer LABEL fuzz)
endif()
if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    cpp20_find_tool(NOBODY_HAS_IT nobody-has-this-tool)
endif()
