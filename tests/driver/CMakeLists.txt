cpp20_add_test(driver
    SOURCES test_driver.cpp
    DEPENDS driver
)
target_compile_definitions(cpp20-compiler-driver-tests PRIVATE
    PROJECT_VERSION="${PROJECT_VERSION}")

# These two run the program itself instead of calling the driver from the test. Any
# file is good as input: no phase reads it yet.
cpp20_add_test(driver
    NAME program-version
    COMMAND cpp20-compiler --version
)
cpp20_add_test(driver
    NAME program-exit-code
    COMMAND cpp20-compiler -c "${CMAKE_CURRENT_LIST_FILE}"
    EXIT_CODE 3
)
