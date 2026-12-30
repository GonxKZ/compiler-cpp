cmake_minimum_required(VERSION 3.25)

project(cpp20-compiler
    VERSION 0.1.0
    DESCRIPTION "C++20 compiler for Windows x64, written from scratch"
    HOMEPAGE_URL "https://github.com/GonxKZ/compiler-cpp"
    LANGUAGES CXX
)

option(CPP20_COMPILER_BUILD_TESTS "Build the tests" ON)
option(CPP20_COMPILER_WARNINGS_AS_ERRORS "Stop the build on any warning" OFF)
option(CPP20_COMPILER_SANITIZE "Build with AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
option(CPP20_COMPILER_REQUIRE_TOOLS "Stop if a program that some test needs is missing" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(GNUInstallDirs)
include(Modules)
include(Sanitizers)
include(Sources)
include(Warnings)

add_subdirectory(src)
add_subdirectory(examples)

if(CPP20_COMPILER_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
    # Last, because it checks the sources of every target above.
    cpp20_add_source_check()
endif()

install(FILES LICENSE README.md DESTINATION "${CMAKE_INSTALL_DOCDIR}")
