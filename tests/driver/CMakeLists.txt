# A test can only make a terminal on Linux.
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(color_test test_color.cpp)
else()
    cpp20_register_sources(test_color.cpp)
endif()
cpp20_add_test(driver
    SOURCES
        ${color_test}
        run_driver.h
        test_battery.cpp
        test_command_line.cpp
        test_driver.cpp
        test_errors.cpp
        test_phases.cpp
    DEPENDS driver
)
target_compile_definitions(cpp20-compiler-driver-tests PRIVATE
    PROJECT_VERSION="${PROJECT_VERSION}"
    SOURCE_DIR="${PROJECT_SOURCE_DIR}")

# The program itself, from the outside. Only Windows can run what it makes.
if(WIN32)
    cpp20_find_tool(MSVC_LINK link)
    set(linker "${MSVC_LINK}")
    set(tools MSVC_LINK)
else()
    cpp20_find_tool(LLD_LINK lld-link-21 lld-link)
    cpp20_find_tool(LLVM_READOBJ llvm-readobj-21 llvm-readobj)
    set(linker "${LLD_LINK}")
    set(tools LLD_LINK LLVM_READOBJ)
endif()
cpp20_add_test(driver
    NAME first-program
    COMMAND "${CMAKE_COMMAND}"
        -D "COMPILER=$<TARGET_FILE:cpp20-compiler>"
        -D "LINKER=${linker}"
        -D "READOBJ=${LLVM_READOBJ}"
        -D "CAN_RUN=${WIN32}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/test_program.cmake"
    TOOLS ${tools}
)
cpp20_add_test(driver
    NAME program-version
    COMMAND cpp20-compiler --version
)
cpp20_add_test(driver
    NAME program-exit-code
    COMMAND cpp20-compiler -c "${CMAKE_CURRENT_LIST_FILE}"
    EXIT_CODE 1
)
