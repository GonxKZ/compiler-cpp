add_library(cpp20-compiler-test-main STATIC main.cpp)
target_link_libraries(cpp20-compiler-test-main PUBLIC GTest::gmock)
cpp20_enable_warnings(cpp20-compiler-test-main)
cpp20_register_sources(main.cpp)

cpp20_add_test(support SOURCES test_main.cpp)
